// Lean compiler output
// Module: Leanfran.Embed.Batch
// Imports: public import Init public meta import Init public import Leanfran.Embed.Types public import Leanfran.Module.Job public import Leanfran.Module.Summary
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
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
lean_object* l_IO_FS_createDirAll(lean_object*);
lean_object* l_String_toName(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Common_json(lean_object*, lean_object*);
lean_object* l_Lean_Json_mergeObj(lean_object*, lean_object*);
lean_object* l_System_FilePath_fileName(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_array_get_size(lean_object*);
size_t lean_array_size(lean_object*);
lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Scan_closure_spec__1_spec__2(lean_object*, lean_object*, size_t, size_t);
lean_object* l_Array_zipIdx___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Json_pretty(lean_object*, lean_object*);
lean_object* l_IO_FS_writeFile(lean_object*, lean_object*);
lean_object* l_IO_Process_output(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lean_io_error_to_string(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(lean_object*, lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_array_fswap(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
uint8_t lean_string_dec_lt(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
lean_object* lean_io_symlink_metadata(lean_object*);
uint8_t l_IO_FS_instBEqFileType_beq(uint8_t, uint8_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(lean_object*, lean_object*);
lean_object* lean_mk_array(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Scan_closure_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint32_t lean_io_process_get_pid();
lean_object* lean_uint32_to_nat(uint32_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readSummaries(lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
uint8_t l_System_FilePath_isDir(lean_object*);
lean_object* l_System_FilePath_walkDir(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__1(lean_object*, size_t, size_t, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_order_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_order_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Batch_order_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Batch_order_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__0;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Batch_stageDir___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "stage-"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_stageDir___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Batch_stageDir___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_stageDir(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_stageDir___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___lam__0(uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_filesUnder_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_filesUnder_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Batch_job___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_job___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Batch_job___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_job(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = " exited with "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "batch.json"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "env"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "--lang"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "module"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "generate"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "--batch"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "--output"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "json"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "--import"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__9_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__10;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(1, 1, 1, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__11_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = " env leanfran --lang "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = " module generate"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__13_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "could not run "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__14_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__15_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_run_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_run_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_order_spec__0(lean_object* v_as_1_, size_t v_sz_2_, size_t v_i_3_, lean_object* v_b_4_){
_start:
{
uint8_t v___x_5_; 
v___x_5_ = lean_usize_dec_lt(v_i_3_, v_sz_2_);
if (v___x_5_ == 0)
{
return v_b_4_;
}
else
{
lean_object* v_a_6_; lean_object* v_name_7_; lean_object* v___x_8_; lean_object* v___x_9_; size_t v___x_10_; size_t v___x_11_; 
v_a_6_ = lean_array_uget_borrowed(v_as_1_, v_i_3_);
v_name_7_ = lean_ctor_get(v_a_6_, 0);
v___x_8_ = lean_box(0);
lean_inc_ref(v_name_7_);
v___x_9_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_b_4_, v_name_7_, v___x_8_);
v___x_10_ = ((size_t)1ULL);
v___x_11_ = lean_usize_add(v_i_3_, v___x_10_);
v_i_3_ = v___x_11_;
v_b_4_ = v___x_9_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_order_spec__0___boxed(lean_object* v_as_13_, lean_object* v_sz_14_, lean_object* v_i_15_, lean_object* v_b_16_){
_start:
{
size_t v_sz_boxed_17_; size_t v_i_boxed_18_; lean_object* v_res_19_; 
v_sz_boxed_17_ = lean_unbox_usize(v_sz_14_);
lean_dec(v_sz_14_);
v_i_boxed_18_ = lean_unbox_usize(v_i_15_);
lean_dec(v_i_15_);
v_res_19_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_order_spec__0(v_as_13_, v_sz_boxed_17_, v_i_boxed_18_, v_b_16_);
lean_dec_ref(v_as_13_);
return v_res_19_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Batch_order_spec__2(lean_object* v___x_20_, lean_object* v_blocks_21_, lean_object* v___x_22_, lean_object* v___x_23_, lean_object* v___x_24_, lean_object* v_as_25_, size_t v_i_26_, size_t v_stop_27_){
_start:
{
uint8_t v___x_32_; 
v___x_32_ = lean_usize_dec_eq(v_i_26_, v_stop_27_);
if (v___x_32_ == 0)
{
lean_object* v___x_33_; uint8_t v___x_34_; uint8_t v___y_36_; lean_object* v___x_37_; uint8_t v___x_38_; 
v___x_33_ = lean_unsigned_to_nat(0u);
v___x_34_ = 1;
v___x_37_ = lean_array_uget_borrowed(v_as_25_, v_i_26_);
v___x_38_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_20_, v___x_37_);
if (v___x_38_ == 0)
{
uint8_t v___x_39_; 
v___x_39_ = lean_nat_dec_lt(v___x_33_, v___x_23_);
if (v___x_39_ == 0)
{
goto v___jp_28_;
}
else
{
uint8_t v___x_40_; lean_object* v___y_42_; lean_object* v___x_47_; uint8_t v___x_48_; 
v___x_40_ = lean_nat_dec_lt(v___x_33_, v___x_22_);
v___x_47_ = lean_array_get_size(v_blocks_21_);
v___x_48_ = lean_nat_dec_le(v___x_23_, v___x_47_);
if (v___x_48_ == 0)
{
v___y_42_ = v___x_47_;
goto v___jp_41_;
}
else
{
lean_inc(v___x_23_);
v___y_42_ = v___x_23_;
goto v___jp_41_;
}
v___jp_41_:
{
uint8_t v___x_43_; 
v___x_43_ = lean_nat_dec_lt(v___x_33_, v___y_42_);
if (v___x_43_ == 0)
{
lean_dec(v___y_42_);
goto v___jp_28_;
}
else
{
size_t v___x_44_; size_t v___x_45_; uint8_t v___x_46_; 
v___x_44_ = ((size_t)0ULL);
v___x_45_ = lean_usize_of_nat(v___y_42_);
lean_dec(v___y_42_);
v___x_46_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Scan_closure_spec__1_spec__2(v___x_37_, v_blocks_21_, v___x_44_, v___x_45_);
if (v___x_46_ == 0)
{
v___y_36_ = v___x_46_;
goto v___jp_35_;
}
else
{
if (v___x_38_ == 0)
{
v___y_36_ = v___x_40_;
goto v___jp_35_;
}
else
{
v___y_36_ = v___x_38_;
goto v___jp_35_;
}
}
}
}
}
}
else
{
uint8_t v___x_49_; 
v___x_49_ = lean_nat_dec_eq(v___x_24_, v___x_33_);
v___y_36_ = v___x_49_;
goto v___jp_35_;
}
v___jp_35_:
{
if (v___y_36_ == 0)
{
goto v___jp_28_;
}
else
{
lean_dec(v___x_23_);
return v___x_34_;
}
}
}
else
{
uint8_t v___x_50_; 
lean_dec(v___x_23_);
v___x_50_ = 0;
return v___x_50_;
}
v___jp_28_:
{
size_t v___x_29_; size_t v___x_30_; 
v___x_29_ = ((size_t)1ULL);
v___x_30_ = lean_usize_add(v_i_26_, v___x_29_);
v_i_26_ = v___x_30_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Batch_order_spec__2___boxed(lean_object* v___x_51_, lean_object* v_blocks_52_, lean_object* v___x_53_, lean_object* v___x_54_, lean_object* v___x_55_, lean_object* v_as_56_, lean_object* v_i_57_, lean_object* v_stop_58_){
_start:
{
size_t v_i_boxed_59_; size_t v_stop_boxed_60_; uint8_t v_res_61_; lean_object* v_r_62_; 
v_i_boxed_59_ = lean_unbox_usize(v_i_57_);
lean_dec(v_i_57_);
v_stop_boxed_60_ = lean_unbox_usize(v_stop_58_);
lean_dec(v_stop_58_);
v_res_61_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Batch_order_spec__2(v___x_51_, v_blocks_52_, v___x_53_, v___x_54_, v___x_55_, v_as_56_, v_i_boxed_59_, v_stop_boxed_60_);
lean_dec_ref(v_as_56_);
lean_dec(v___x_55_);
lean_dec(v___x_53_);
lean_dec_ref(v_blocks_52_);
lean_dec_ref(v___x_51_);
v_r_62_ = lean_box(v_res_61_);
return v_r_62_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__3(lean_object* v___x_63_, lean_object* v_blocks_64_, lean_object* v___x_65_, lean_object* v___x_66_, lean_object* v___x_67_, lean_object* v_as_68_, size_t v_i_69_, size_t v_stop_70_, lean_object* v_b_71_){
_start:
{
lean_object* v___y_73_; uint8_t v___x_77_; 
v___x_77_ = lean_usize_dec_eq(v_i_69_, v_stop_70_);
if (v___x_77_ == 0)
{
lean_object* v___x_78_; lean_object* v_uses_79_; lean_object* v___x_80_; lean_object* v___x_81_; uint8_t v___x_82_; 
v___x_78_ = lean_array_uget_borrowed(v_as_68_, v_i_69_);
v_uses_79_ = lean_ctor_get(v___x_78_, 8);
v___x_80_ = lean_unsigned_to_nat(0u);
v___x_81_ = lean_array_get_size(v_uses_79_);
v___x_82_ = lean_nat_dec_lt(v___x_80_, v___x_81_);
if (v___x_82_ == 0)
{
lean_object* v___x_83_; 
lean_inc(v___x_78_);
v___x_83_ = lean_array_push(v_b_71_, v___x_78_);
v___y_73_ = v___x_83_;
goto v___jp_72_;
}
else
{
if (v___x_82_ == 0)
{
lean_object* v___x_84_; 
lean_inc(v___x_78_);
v___x_84_ = lean_array_push(v_b_71_, v___x_78_);
v___y_73_ = v___x_84_;
goto v___jp_72_;
}
else
{
size_t v___x_85_; size_t v___x_86_; uint8_t v___x_87_; 
v___x_85_ = ((size_t)0ULL);
v___x_86_ = lean_usize_of_nat(v___x_81_);
lean_inc(v___x_66_);
v___x_87_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Batch_order_spec__2(v___x_63_, v_blocks_64_, v___x_65_, v___x_66_, v___x_67_, v_uses_79_, v___x_85_, v___x_86_);
if (v___x_87_ == 0)
{
lean_object* v___x_88_; 
lean_inc(v___x_78_);
v___x_88_ = lean_array_push(v_b_71_, v___x_78_);
v___y_73_ = v___x_88_;
goto v___jp_72_;
}
else
{
v___y_73_ = v_b_71_;
goto v___jp_72_;
}
}
}
}
else
{
lean_dec(v___x_66_);
return v_b_71_;
}
v___jp_72_:
{
size_t v___x_74_; size_t v___x_75_; 
v___x_74_ = ((size_t)1ULL);
v___x_75_ = lean_usize_add(v_i_69_, v___x_74_);
v_i_69_ = v___x_75_;
v_b_71_ = v___y_73_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__3___boxed(lean_object* v___x_89_, lean_object* v_blocks_90_, lean_object* v___x_91_, lean_object* v___x_92_, lean_object* v___x_93_, lean_object* v_as_94_, lean_object* v_i_95_, lean_object* v_stop_96_, lean_object* v_b_97_){
_start:
{
size_t v_i_boxed_98_; size_t v_stop_boxed_99_; lean_object* v_res_100_; 
v_i_boxed_98_ = lean_unbox_usize(v_i_95_);
lean_dec(v_i_95_);
v_stop_boxed_99_ = lean_unbox_usize(v_stop_96_);
lean_dec(v_stop_96_);
v_res_100_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__3(v___x_89_, v_blocks_90_, v___x_91_, v___x_92_, v___x_93_, v_as_94_, v_i_boxed_98_, v_stop_boxed_99_, v_b_97_);
lean_dec_ref(v_as_94_);
lean_dec(v___x_93_);
lean_dec(v___x_91_);
lean_dec_ref(v_blocks_90_);
lean_dec_ref(v___x_89_);
return v_res_100_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__1(lean_object* v___x_101_, lean_object* v_as_102_, size_t v_i_103_, size_t v_stop_104_, lean_object* v_b_105_){
_start:
{
lean_object* v___y_107_; uint8_t v___x_111_; 
v___x_111_ = lean_usize_dec_eq(v_i_103_, v_stop_104_);
if (v___x_111_ == 0)
{
lean_object* v___x_112_; lean_object* v_name_113_; uint8_t v___x_114_; 
v___x_112_ = lean_array_uget_borrowed(v_as_102_, v_i_103_);
v_name_113_ = lean_ctor_get(v___x_112_, 0);
v___x_114_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_101_, v_name_113_);
if (v___x_114_ == 0)
{
lean_object* v___x_115_; 
lean_inc(v___x_112_);
v___x_115_ = lean_array_push(v_b_105_, v___x_112_);
v___y_107_ = v___x_115_;
goto v___jp_106_;
}
else
{
v___y_107_ = v_b_105_;
goto v___jp_106_;
}
}
else
{
return v_b_105_;
}
v___jp_106_:
{
size_t v___x_108_; size_t v___x_109_; 
v___x_108_ = ((size_t)1ULL);
v___x_109_ = lean_usize_add(v_i_103_, v___x_108_);
v_i_103_ = v___x_109_;
v_b_105_ = v___y_107_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__1___boxed(lean_object* v___x_116_, lean_object* v_as_117_, lean_object* v_i_118_, lean_object* v_stop_119_, lean_object* v_b_120_){
_start:
{
size_t v_i_boxed_121_; size_t v_stop_boxed_122_; lean_object* v_res_123_; 
v_i_boxed_121_ = lean_unbox_usize(v_i_118_);
lean_dec(v_i_118_);
v_stop_boxed_122_ = lean_unbox_usize(v_stop_119_);
lean_dec(v_stop_119_);
v_res_123_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__1(v___x_116_, v_as_117_, v_i_boxed_121_, v_stop_boxed_122_, v_b_120_);
lean_dec_ref(v_as_117_);
lean_dec_ref(v___x_116_);
return v_res_123_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg(lean_object* v_blocks_126_, lean_object* v___x_127_, lean_object* v_a_128_){
_start:
{
lean_object* v___y_130_; lean_object* v___y_131_; lean_object* v___y_132_; lean_object* v_snd_136_; lean_object* v_fst_137_; lean_object* v___x_139_; uint8_t v_isShared_140_; uint8_t v_isSharedCheck_182_; 
v_snd_136_ = lean_ctor_get(v_a_128_, 1);
v_fst_137_ = lean_ctor_get(v_a_128_, 0);
v_isSharedCheck_182_ = !lean_is_exclusive(v_a_128_);
if (v_isSharedCheck_182_ == 0)
{
v___x_139_ = v_a_128_;
v_isShared_140_ = v_isSharedCheck_182_;
goto v_resetjp_138_;
}
else
{
lean_inc(v_snd_136_);
lean_inc(v_fst_137_);
lean_dec(v_a_128_);
v___x_139_ = lean_box(0);
v_isShared_140_ = v_isSharedCheck_182_;
goto v_resetjp_138_;
}
v___jp_129_:
{
lean_object* v___x_133_; lean_object* v___x_134_; 
v___x_133_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_133_, 0, v___y_130_);
lean_ctor_set(v___x_133_, 1, v___y_132_);
v___x_134_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_134_, 0, v___y_131_);
lean_ctor_set(v___x_134_, 1, v___x_133_);
v_a_128_ = v___x_134_;
goto _start;
}
v_resetjp_138_:
{
lean_object* v_fst_141_; lean_object* v_snd_142_; lean_object* v___x_144_; uint8_t v_isShared_145_; uint8_t v_isSharedCheck_181_; 
v_fst_141_ = lean_ctor_get(v_snd_136_, 0);
v_snd_142_ = lean_ctor_get(v_snd_136_, 1);
v_isSharedCheck_181_ = !lean_is_exclusive(v_snd_136_);
if (v_isSharedCheck_181_ == 0)
{
v___x_144_ = v_snd_136_;
v_isShared_145_ = v_isSharedCheck_181_;
goto v_resetjp_143_;
}
else
{
lean_inc(v_snd_142_);
lean_inc(v_fst_141_);
lean_dec(v_snd_136_);
v___x_144_ = lean_box(0);
v_isShared_145_ = v_isSharedCheck_181_;
goto v_resetjp_143_;
}
v_resetjp_143_:
{
lean_object* v___x_146_; lean_object* v___x_147_; lean_object* v___y_149_; lean_object* v___y_162_; uint8_t v___x_165_; 
v___x_146_ = lean_unsigned_to_nat(0u);
v___x_147_ = lean_array_get_size(v_snd_142_);
v___x_165_ = lean_nat_dec_eq(v___x_147_, v___x_146_);
if (v___x_165_ == 0)
{
lean_object* v___x_166_; uint8_t v___x_167_; 
lean_del_object(v___x_144_);
lean_del_object(v___x_139_);
v___x_166_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg___closed__0));
v___x_167_ = lean_nat_dec_lt(v___x_146_, v___x_147_);
if (v___x_167_ == 0)
{
v___y_162_ = v___x_166_;
goto v___jp_161_;
}
else
{
uint8_t v___x_168_; 
v___x_168_ = lean_nat_dec_le(v___x_147_, v___x_147_);
if (v___x_168_ == 0)
{
if (v___x_167_ == 0)
{
v___y_162_ = v___x_166_;
goto v___jp_161_;
}
else
{
size_t v___x_169_; size_t v___x_170_; lean_object* v___x_171_; 
v___x_169_ = ((size_t)0ULL);
v___x_170_ = lean_usize_of_nat(v___x_147_);
lean_inc(v___x_127_);
v___x_171_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__3(v_fst_141_, v_blocks_126_, v___x_147_, v___x_127_, v___x_147_, v_snd_142_, v___x_169_, v___x_170_, v___x_166_);
v___y_162_ = v___x_171_;
goto v___jp_161_;
}
}
else
{
size_t v___x_172_; size_t v___x_173_; lean_object* v___x_174_; 
v___x_172_ = ((size_t)0ULL);
v___x_173_ = lean_usize_of_nat(v___x_147_);
lean_inc(v___x_127_);
v___x_174_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__3(v_fst_141_, v_blocks_126_, v___x_147_, v___x_127_, v___x_147_, v_snd_142_, v___x_172_, v___x_173_, v___x_166_);
v___y_162_ = v___x_174_;
goto v___jp_161_;
}
}
}
else
{
lean_object* v___x_176_; 
lean_dec(v___x_127_);
if (v_isShared_145_ == 0)
{
v___x_176_ = v___x_144_;
goto v_reusejp_175_;
}
else
{
lean_object* v_reuseFailAlloc_180_; 
v_reuseFailAlloc_180_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_180_, 0, v_fst_141_);
lean_ctor_set(v_reuseFailAlloc_180_, 1, v_snd_142_);
v___x_176_ = v_reuseFailAlloc_180_;
goto v_reusejp_175_;
}
v_reusejp_175_:
{
lean_object* v___x_178_; 
if (v_isShared_140_ == 0)
{
lean_ctor_set(v___x_139_, 1, v___x_176_);
v___x_178_ = v___x_139_;
goto v_reusejp_177_;
}
else
{
lean_object* v_reuseFailAlloc_179_; 
v_reuseFailAlloc_179_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_179_, 0, v_fst_137_);
lean_ctor_set(v_reuseFailAlloc_179_, 1, v___x_176_);
v___x_178_ = v_reuseFailAlloc_179_;
goto v_reusejp_177_;
}
v_reusejp_177_:
{
return v___x_178_;
}
}
}
v___jp_148_:
{
size_t v_sz_150_; size_t v___x_151_; lean_object* v___x_152_; lean_object* v___x_153_; lean_object* v___x_154_; uint8_t v___x_155_; 
v_sz_150_ = lean_array_size(v___y_149_);
v___x_151_ = ((size_t)0ULL);
v___x_152_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_order_spec__0(v___y_149_, v_sz_150_, v___x_151_, v_fst_141_);
v___x_153_ = l_Array_append___redArg(v_fst_137_, v___y_149_);
lean_dec_ref(v___y_149_);
v___x_154_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg___closed__0));
v___x_155_ = lean_nat_dec_lt(v___x_146_, v___x_147_);
if (v___x_155_ == 0)
{
lean_dec(v_snd_142_);
v___y_130_ = v___x_152_;
v___y_131_ = v___x_153_;
v___y_132_ = v___x_154_;
goto v___jp_129_;
}
else
{
uint8_t v___x_156_; 
v___x_156_ = lean_nat_dec_le(v___x_147_, v___x_147_);
if (v___x_156_ == 0)
{
if (v___x_155_ == 0)
{
lean_dec(v_snd_142_);
v___y_130_ = v___x_152_;
v___y_131_ = v___x_153_;
v___y_132_ = v___x_154_;
goto v___jp_129_;
}
else
{
size_t v___x_157_; lean_object* v___x_158_; 
v___x_157_ = lean_usize_of_nat(v___x_147_);
v___x_158_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__1(v___x_152_, v_snd_142_, v___x_151_, v___x_157_, v___x_154_);
lean_dec(v_snd_142_);
v___y_130_ = v___x_152_;
v___y_131_ = v___x_153_;
v___y_132_ = v___x_158_;
goto v___jp_129_;
}
}
else
{
size_t v___x_159_; lean_object* v___x_160_; 
v___x_159_ = lean_usize_of_nat(v___x_147_);
v___x_160_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Batch_order_spec__1(v___x_152_, v_snd_142_, v___x_151_, v___x_159_, v___x_154_);
lean_dec(v_snd_142_);
v___y_130_ = v___x_152_;
v___y_131_ = v___x_153_;
v___y_132_ = v___x_160_;
goto v___jp_129_;
}
}
}
v___jp_161_:
{
lean_object* v___x_163_; uint8_t v___x_164_; 
v___x_163_ = lean_array_get_size(v___y_162_);
v___x_164_ = lean_nat_dec_eq(v___x_163_, v___x_146_);
if (v___x_164_ == 0)
{
v___y_149_ = v___y_162_;
goto v___jp_148_;
}
else
{
lean_dec_ref(v___y_162_);
lean_inc(v_snd_142_);
v___y_149_ = v_snd_142_;
goto v___jp_148_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg___boxed(lean_object* v_blocks_183_, lean_object* v___x_184_, lean_object* v_a_185_){
_start:
{
lean_object* v_res_186_; 
v_res_186_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg(v_blocks_183_, v___x_184_, v_a_185_);
lean_dec_ref(v_blocks_183_);
return v_res_186_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__0(void){
_start:
{
lean_object* v___x_187_; lean_object* v___x_188_; lean_object* v___x_189_; 
v___x_187_ = lean_box(0);
v___x_188_ = lean_unsigned_to_nat(16u);
v___x_189_ = lean_mk_array(v___x_188_, v___x_187_);
return v___x_189_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__1(void){
_start:
{
lean_object* v___x_190_; lean_object* v___x_191_; lean_object* v_done_192_; 
v___x_190_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__0);
v___x_191_ = lean_unsigned_to_nat(0u);
v_done_192_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_done_192_, 0, v___x_191_);
lean_ctor_set(v_done_192_, 1, v___x_190_);
return v_done_192_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order(lean_object* v_blocks_193_){
_start:
{
lean_object* v___x_194_; lean_object* v_result_195_; lean_object* v_done_196_; lean_object* v___x_197_; lean_object* v___y_199_; lean_object* v___y_205_; lean_object* v___y_206_; uint8_t v___x_208_; 
v___x_194_ = lean_unsigned_to_nat(0u);
v_result_195_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg___closed__0));
v_done_196_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order___closed__1);
v___x_197_ = lean_array_get_size(v_blocks_193_);
v___x_208_ = lean_nat_dec_eq(v___x_197_, v___x_194_);
if (v___x_208_ == 0)
{
lean_object* v___x_209_; lean_object* v___x_210_; lean_object* v___y_212_; uint8_t v___x_214_; 
v___x_209_ = lean_unsigned_to_nat(1u);
v___x_210_ = lean_nat_sub(v___x_197_, v___x_209_);
v___x_214_ = lean_nat_dec_le(v___x_194_, v___x_210_);
if (v___x_214_ == 0)
{
lean_inc(v___x_210_);
v___y_212_ = v___x_210_;
goto v___jp_211_;
}
else
{
v___y_212_ = v___x_194_;
goto v___jp_211_;
}
v___jp_211_:
{
uint8_t v___x_213_; 
v___x_213_ = lean_nat_dec_le(v___y_212_, v___x_210_);
if (v___x_213_ == 0)
{
lean_dec(v___x_210_);
lean_inc(v___y_212_);
v___y_205_ = v___y_212_;
v___y_206_ = v___y_212_;
goto v___jp_204_;
}
else
{
v___y_205_ = v___y_212_;
v___y_206_ = v___x_210_;
goto v___jp_204_;
}
}
}
else
{
lean_inc_ref(v_blocks_193_);
v___y_199_ = v_blocks_193_;
goto v___jp_198_;
}
v___jp_198_:
{
lean_object* v___x_200_; lean_object* v___x_201_; lean_object* v___x_202_; lean_object* v_fst_203_; 
v___x_200_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_200_, 0, v_done_196_);
lean_ctor_set(v___x_200_, 1, v___y_199_);
v___x_201_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_201_, 0, v_result_195_);
lean_ctor_set(v___x_201_, 1, v___x_200_);
v___x_202_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg(v_blocks_193_, v___x_197_, v___x_201_);
lean_dec_ref(v_blocks_193_);
v_fst_203_ = lean_ctor_get(v___x_202_, 0);
lean_inc(v_fst_203_);
lean_dec_ref(v___x_202_);
return v_fst_203_;
}
v___jp_204_:
{
lean_object* v___x_207_; 
lean_inc_ref(v_blocks_193_);
v___x_207_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Scan_closure_spec__3___redArg(v___x_197_, v_blocks_193_, v___y_205_, v___y_206_);
lean_dec(v___y_206_);
v___y_199_ = v___x_207_;
goto v___jp_198_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4(lean_object* v_blocks_215_, lean_object* v___x_216_, lean_object* v_inst_217_, lean_object* v_a_218_){
_start:
{
lean_object* v___x_219_; 
v___x_219_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___redArg(v_blocks_215_, v___x_216_, v_a_218_);
return v___x_219_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4___boxed(lean_object* v_blocks_220_, lean_object* v___x_221_, lean_object* v_inst_222_, lean_object* v_a_223_){
_start:
{
lean_object* v_res_224_; 
v_res_224_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Batch_order_spec__4(v_blocks_220_, v___x_221_, v_inst_222_, v_a_223_);
lean_dec_ref(v_blocks_220_);
return v_res_224_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_stageDir(lean_object* v_ctx_226_){
_start:
{
uint32_t v___x_228_; lean_object* v_state_229_; lean_object* v___x_230_; lean_object* v___x_231_; lean_object* v___x_232_; lean_object* v___x_233_; lean_object* v___x_234_; lean_object* v___x_235_; 
v___x_228_ = lean_io_process_get_pid();
v_state_229_ = lean_ctor_get(v_ctx_226_, 3);
lean_inc_ref(v_state_229_);
lean_dec_ref(v_ctx_226_);
v___x_230_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Batch_stageDir___closed__0));
v___x_231_ = lean_uint32_to_nat(v___x_228_);
v___x_232_ = l_Nat_reprFast(v___x_231_);
v___x_233_ = lean_string_append(v___x_230_, v___x_232_);
lean_dec_ref(v___x_232_);
v___x_234_ = l_System_FilePath_join(v_state_229_, v___x_233_);
v___x_235_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_235_, 0, v___x_234_);
return v___x_235_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_stageDir___boxed(lean_object* v_ctx_236_, lean_object* v_a_237_){
_start:
{
lean_object* v_res_238_; 
v_res_238_ = lp_leanfran_x2dcpp_Leanfran_Embed_Batch_stageDir(v_ctx_236_);
return v_res_238_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___lam__0(uint8_t v_val_239_, lean_object* v_x_240_){
_start:
{
lean_object* v___x_242_; lean_object* v___x_243_; 
v___x_242_ = lean_box(v_val_239_);
v___x_243_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_243_, 0, v___x_242_);
return v___x_243_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___lam__0___boxed(lean_object* v_val_244_, lean_object* v_x_245_, lean_object* v___y_246_){
_start:
{
uint8_t v_val_937__boxed_247_; lean_object* v_res_248_; 
v_val_937__boxed_247_ = lean_unbox(v_val_244_);
v_res_248_ = lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___lam__0(v_val_937__boxed_247_, v_x_245_);
lean_dec_ref(v_x_245_);
return v_res_248_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_filesUnder_spec__0(lean_object* v_dir_249_, lean_object* v_as_250_, size_t v_sz_251_, size_t v_i_252_, lean_object* v_b_253_){
_start:
{
lean_object* v_a_256_; uint8_t v___x_260_; 
v___x_260_ = lean_usize_dec_lt(v_i_252_, v_sz_251_);
if (v___x_260_ == 0)
{
lean_object* v___x_261_; 
lean_dec_ref(v_dir_249_);
v___x_261_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_261_, 0, v_b_253_);
return v___x_261_;
}
else
{
lean_object* v_a_262_; lean_object* v___x_263_; 
v_a_262_ = lean_array_uget_borrowed(v_as_250_, v_i_252_);
v___x_263_ = lean_io_symlink_metadata(v_a_262_);
if (lean_obj_tag(v___x_263_) == 0)
{
lean_object* v_a_264_; uint8_t v_type_265_; uint8_t v___x_266_; uint8_t v___x_267_; 
v_a_264_ = lean_ctor_get(v___x_263_, 0);
lean_inc(v_a_264_);
lean_dec_ref_known(v___x_263_, 1);
v_type_265_ = lean_ctor_get_uint8(v_a_264_, sizeof(void*)*2 + 16);
lean_dec(v_a_264_);
v___x_266_ = 1;
v___x_267_ = l_IO_FS_instBEqFileType_beq(v_type_265_, v___x_266_);
if (v___x_267_ == 0)
{
v_a_256_ = v_b_253_;
goto v___jp_255_;
}
else
{
lean_object* v___x_268_; 
lean_inc(v_a_262_);
lean_inc_ref(v_dir_249_);
v___x_268_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_dir_249_, v_a_262_);
if (lean_obj_tag(v___x_268_) == 1)
{
lean_object* v_val_269_; lean_object* v___x_270_; 
v_val_269_ = lean_ctor_get(v___x_268_, 0);
lean_inc(v_val_269_);
lean_dec_ref_known(v___x_268_, 1);
v___x_270_ = lean_array_push(v_b_253_, v_val_269_);
v_a_256_ = v___x_270_;
goto v___jp_255_;
}
else
{
lean_dec(v___x_268_);
v_a_256_ = v_b_253_;
goto v___jp_255_;
}
}
}
else
{
lean_object* v_a_271_; lean_object* v___x_273_; uint8_t v_isShared_274_; uint8_t v_isSharedCheck_278_; 
lean_dec_ref(v_b_253_);
lean_dec_ref(v_dir_249_);
v_a_271_ = lean_ctor_get(v___x_263_, 0);
v_isSharedCheck_278_ = !lean_is_exclusive(v___x_263_);
if (v_isSharedCheck_278_ == 0)
{
v___x_273_ = v___x_263_;
v_isShared_274_ = v_isSharedCheck_278_;
goto v_resetjp_272_;
}
else
{
lean_inc(v_a_271_);
lean_dec(v___x_263_);
v___x_273_ = lean_box(0);
v_isShared_274_ = v_isSharedCheck_278_;
goto v_resetjp_272_;
}
v_resetjp_272_:
{
lean_object* v___x_276_; 
if (v_isShared_274_ == 0)
{
v___x_276_ = v___x_273_;
goto v_reusejp_275_;
}
else
{
lean_object* v_reuseFailAlloc_277_; 
v_reuseFailAlloc_277_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_277_, 0, v_a_271_);
v___x_276_ = v_reuseFailAlloc_277_;
goto v_reusejp_275_;
}
v_reusejp_275_:
{
return v___x_276_;
}
}
}
}
v___jp_255_:
{
size_t v___x_257_; size_t v___x_258_; 
v___x_257_ = ((size_t)1ULL);
v___x_258_ = lean_usize_add(v_i_252_, v___x_257_);
v_i_252_ = v___x_258_;
v_b_253_ = v_a_256_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_filesUnder_spec__0___boxed(lean_object* v_dir_279_, lean_object* v_as_280_, lean_object* v_sz_281_, lean_object* v_i_282_, lean_object* v_b_283_, lean_object* v___y_284_){
_start:
{
size_t v_sz_boxed_285_; size_t v_i_boxed_286_; lean_object* v_res_287_; 
v_sz_boxed_285_ = lean_unbox_usize(v_sz_281_);
lean_dec(v_sz_281_);
v_i_boxed_286_ = lean_unbox_usize(v_i_282_);
lean_dec(v_i_282_);
v_res_287_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_filesUnder_spec__0(v_dir_279_, v_as_280_, v_sz_boxed_285_, v_i_boxed_286_, v_b_283_);
lean_dec_ref(v_as_280_);
return v_res_287_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1___redArg(lean_object* v_hi_288_, lean_object* v_pivot_289_, lean_object* v_as_290_, lean_object* v_i_291_, lean_object* v_k_292_){
_start:
{
uint8_t v___x_293_; 
v___x_293_ = lean_nat_dec_lt(v_k_292_, v_hi_288_);
if (v___x_293_ == 0)
{
lean_object* v___x_294_; lean_object* v___x_295_; 
lean_dec(v_k_292_);
v___x_294_ = lean_array_fswap(v_as_290_, v_i_291_, v_hi_288_);
v___x_295_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_295_, 0, v_i_291_);
lean_ctor_set(v___x_295_, 1, v___x_294_);
return v___x_295_;
}
else
{
lean_object* v___x_296_; uint8_t v___x_297_; 
v___x_296_ = lean_array_fget_borrowed(v_as_290_, v_k_292_);
v___x_297_ = lean_string_dec_lt(v___x_296_, v_pivot_289_);
if (v___x_297_ == 0)
{
lean_object* v___x_298_; lean_object* v___x_299_; 
v___x_298_ = lean_unsigned_to_nat(1u);
v___x_299_ = lean_nat_add(v_k_292_, v___x_298_);
lean_dec(v_k_292_);
v_k_292_ = v___x_299_;
goto _start;
}
else
{
lean_object* v___x_301_; lean_object* v___x_302_; lean_object* v___x_303_; lean_object* v___x_304_; 
v___x_301_ = lean_array_fswap(v_as_290_, v_i_291_, v_k_292_);
v___x_302_ = lean_unsigned_to_nat(1u);
v___x_303_ = lean_nat_add(v_i_291_, v___x_302_);
lean_dec(v_i_291_);
v___x_304_ = lean_nat_add(v_k_292_, v___x_302_);
lean_dec(v_k_292_);
v_as_290_ = v___x_301_;
v_i_291_ = v___x_303_;
v_k_292_ = v___x_304_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1___redArg___boxed(lean_object* v_hi_306_, lean_object* v_pivot_307_, lean_object* v_as_308_, lean_object* v_i_309_, lean_object* v_k_310_){
_start:
{
lean_object* v_res_311_; 
v_res_311_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1___redArg(v_hi_306_, v_pivot_307_, v_as_308_, v_i_309_, v_k_310_);
lean_dec_ref(v_pivot_307_);
lean_dec(v_hi_306_);
return v_res_311_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg(lean_object* v_n_312_, lean_object* v_as_313_, lean_object* v_lo_314_, lean_object* v_hi_315_){
_start:
{
lean_object* v___y_317_; uint8_t v___x_327_; 
v___x_327_ = lean_nat_dec_lt(v_lo_314_, v_hi_315_);
if (v___x_327_ == 0)
{
lean_dec(v_lo_314_);
return v_as_313_;
}
else
{
lean_object* v___x_328_; lean_object* v___x_329_; lean_object* v_mid_330_; lean_object* v___y_332_; lean_object* v___y_338_; lean_object* v___x_343_; lean_object* v___x_344_; uint8_t v___x_345_; 
v___x_328_ = lean_nat_add(v_lo_314_, v_hi_315_);
v___x_329_ = lean_unsigned_to_nat(1u);
v_mid_330_ = lean_nat_shiftr(v___x_328_, v___x_329_);
lean_dec(v___x_328_);
v___x_343_ = lean_array_fget_borrowed(v_as_313_, v_mid_330_);
v___x_344_ = lean_array_fget_borrowed(v_as_313_, v_lo_314_);
v___x_345_ = lean_string_dec_lt(v___x_343_, v___x_344_);
if (v___x_345_ == 0)
{
v___y_338_ = v_as_313_;
goto v___jp_337_;
}
else
{
lean_object* v___x_346_; 
v___x_346_ = lean_array_fswap(v_as_313_, v_lo_314_, v_mid_330_);
v___y_338_ = v___x_346_;
goto v___jp_337_;
}
v___jp_331_:
{
lean_object* v___x_333_; lean_object* v___x_334_; uint8_t v___x_335_; 
v___x_333_ = lean_array_fget_borrowed(v___y_332_, v_mid_330_);
v___x_334_ = lean_array_fget_borrowed(v___y_332_, v_hi_315_);
v___x_335_ = lean_string_dec_lt(v___x_333_, v___x_334_);
if (v___x_335_ == 0)
{
lean_dec(v_mid_330_);
v___y_317_ = v___y_332_;
goto v___jp_316_;
}
else
{
lean_object* v___x_336_; 
v___x_336_ = lean_array_fswap(v___y_332_, v_mid_330_, v_hi_315_);
lean_dec(v_mid_330_);
v___y_317_ = v___x_336_;
goto v___jp_316_;
}
}
v___jp_337_:
{
lean_object* v___x_339_; lean_object* v___x_340_; uint8_t v___x_341_; 
v___x_339_ = lean_array_fget_borrowed(v___y_338_, v_hi_315_);
v___x_340_ = lean_array_fget_borrowed(v___y_338_, v_lo_314_);
v___x_341_ = lean_string_dec_lt(v___x_339_, v___x_340_);
if (v___x_341_ == 0)
{
v___y_332_ = v___y_338_;
goto v___jp_331_;
}
else
{
lean_object* v___x_342_; 
v___x_342_ = lean_array_fswap(v___y_338_, v_lo_314_, v_hi_315_);
v___y_332_ = v___x_342_;
goto v___jp_331_;
}
}
}
v___jp_316_:
{
lean_object* v_pivot_318_; lean_object* v___x_319_; lean_object* v_fst_320_; lean_object* v_snd_321_; uint8_t v___x_322_; 
v_pivot_318_ = lean_array_fget(v___y_317_, v_hi_315_);
lean_inc_n(v_lo_314_, 2);
v___x_319_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1___redArg(v_hi_315_, v_pivot_318_, v___y_317_, v_lo_314_, v_lo_314_);
lean_dec(v_pivot_318_);
v_fst_320_ = lean_ctor_get(v___x_319_, 0);
lean_inc(v_fst_320_);
v_snd_321_ = lean_ctor_get(v___x_319_, 1);
lean_inc(v_snd_321_);
lean_dec_ref(v___x_319_);
v___x_322_ = lean_nat_dec_le(v_hi_315_, v_fst_320_);
if (v___x_322_ == 0)
{
lean_object* v___x_323_; lean_object* v___x_324_; lean_object* v___x_325_; 
v___x_323_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg(v_n_312_, v_snd_321_, v_lo_314_, v_fst_320_);
v___x_324_ = lean_unsigned_to_nat(1u);
v___x_325_ = lean_nat_add(v_fst_320_, v___x_324_);
lean_dec(v_fst_320_);
v_as_313_ = v___x_323_;
v_lo_314_ = v___x_325_;
goto _start;
}
else
{
lean_dec(v_fst_320_);
lean_dec(v_lo_314_);
return v_snd_321_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg___boxed(lean_object* v_n_347_, lean_object* v_as_348_, lean_object* v_lo_349_, lean_object* v_hi_350_){
_start:
{
lean_object* v_res_351_; 
v_res_351_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg(v_n_347_, v_as_348_, v_lo_349_, v_hi_350_);
lean_dec(v_hi_350_);
lean_dec(v_n_347_);
return v_res_351_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder(lean_object* v_dir_354_){
_start:
{
uint8_t v___x_356_; 
v___x_356_ = l_System_FilePath_isDir(v_dir_354_);
if (v___x_356_ == 0)
{
lean_object* v___x_357_; lean_object* v___x_358_; 
lean_dec_ref(v_dir_354_);
v___x_357_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___closed__0));
v___x_358_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_358_, 0, v___x_357_);
return v___x_358_;
}
else
{
lean_object* v___x_359_; lean_object* v___f_360_; lean_object* v___x_361_; lean_object* v___x_362_; lean_object* v___x_363_; 
v___x_359_ = lean_box(v___x_356_);
v___f_360_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___lam__0___boxed), 3, 1);
lean_closure_set(v___f_360_, 0, v___x_359_);
v___x_361_ = lean_unsigned_to_nat(0u);
v___x_362_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___closed__0));
lean_inc_ref(v_dir_354_);
v___x_363_ = l_System_FilePath_walkDir(v_dir_354_, v___f_360_);
if (lean_obj_tag(v___x_363_) == 0)
{
lean_object* v_a_364_; lean_object* v___x_366_; uint8_t v_isShared_367_; uint8_t v_isSharedCheck_387_; 
v_a_364_ = lean_ctor_get(v___x_363_, 0);
v_isSharedCheck_387_ = !lean_is_exclusive(v___x_363_);
if (v_isSharedCheck_387_ == 0)
{
v___x_366_ = v___x_363_;
v_isShared_367_ = v_isSharedCheck_387_;
goto v_resetjp_365_;
}
else
{
lean_inc(v_a_364_);
lean_dec(v___x_363_);
v___x_366_ = lean_box(0);
v_isShared_367_ = v_isSharedCheck_387_;
goto v_resetjp_365_;
}
v_resetjp_365_:
{
size_t v_sz_368_; size_t v___x_369_; lean_object* v___x_370_; 
v_sz_368_ = lean_array_size(v_a_364_);
v___x_369_ = ((size_t)0ULL);
v___x_370_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_filesUnder_spec__0(v_dir_354_, v_a_364_, v_sz_368_, v___x_369_, v___x_362_);
lean_dec(v_a_364_);
if (lean_obj_tag(v___x_370_) == 0)
{
lean_object* v_a_371_; lean_object* v___x_372_; lean_object* v___y_374_; lean_object* v___y_375_; uint8_t v___x_380_; 
v_a_371_ = lean_ctor_get(v___x_370_, 0);
lean_inc(v_a_371_);
v___x_372_ = lean_array_get_size(v_a_371_);
v___x_380_ = lean_nat_dec_eq(v___x_372_, v___x_361_);
if (v___x_380_ == 0)
{
lean_object* v___x_381_; lean_object* v___x_382_; lean_object* v___y_384_; uint8_t v___x_386_; 
lean_dec_ref_known(v___x_370_, 1);
v___x_381_ = lean_unsigned_to_nat(1u);
v___x_382_ = lean_nat_sub(v___x_372_, v___x_381_);
v___x_386_ = lean_nat_dec_le(v___x_361_, v___x_382_);
if (v___x_386_ == 0)
{
lean_inc(v___x_382_);
v___y_384_ = v___x_382_;
goto v___jp_383_;
}
else
{
v___y_384_ = v___x_361_;
goto v___jp_383_;
}
v___jp_383_:
{
uint8_t v___x_385_; 
v___x_385_ = lean_nat_dec_le(v___y_384_, v___x_382_);
if (v___x_385_ == 0)
{
lean_dec(v___x_382_);
lean_inc(v___y_384_);
v___y_374_ = v___y_384_;
v___y_375_ = v___y_384_;
goto v___jp_373_;
}
else
{
v___y_374_ = v___y_384_;
v___y_375_ = v___x_382_;
goto v___jp_373_;
}
}
}
else
{
lean_dec(v_a_371_);
lean_del_object(v___x_366_);
return v___x_370_;
}
v___jp_373_:
{
lean_object* v___x_376_; lean_object* v___x_378_; 
v___x_376_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg(v___x_372_, v_a_371_, v___y_374_, v___y_375_);
lean_dec(v___y_375_);
if (v_isShared_367_ == 0)
{
lean_ctor_set(v___x_366_, 0, v___x_376_);
v___x_378_ = v___x_366_;
goto v_reusejp_377_;
}
else
{
lean_object* v_reuseFailAlloc_379_; 
v_reuseFailAlloc_379_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_379_, 0, v___x_376_);
v___x_378_ = v_reuseFailAlloc_379_;
goto v_reusejp_377_;
}
v_reusejp_377_:
{
return v___x_378_;
}
}
}
else
{
lean_del_object(v___x_366_);
return v___x_370_;
}
}
}
else
{
lean_object* v_a_388_; lean_object* v___x_390_; uint8_t v_isShared_391_; uint8_t v_isSharedCheck_395_; 
lean_dec_ref(v_dir_354_);
v_a_388_ = lean_ctor_get(v___x_363_, 0);
v_isSharedCheck_395_ = !lean_is_exclusive(v___x_363_);
if (v_isSharedCheck_395_ == 0)
{
v___x_390_ = v___x_363_;
v_isShared_391_ = v_isSharedCheck_395_;
goto v_resetjp_389_;
}
else
{
lean_inc(v_a_388_);
lean_dec(v___x_363_);
v___x_390_ = lean_box(0);
v_isShared_391_ = v_isSharedCheck_395_;
goto v_resetjp_389_;
}
v_resetjp_389_:
{
lean_object* v___x_393_; 
if (v_isShared_391_ == 0)
{
v___x_393_ = v___x_390_;
goto v_reusejp_392_;
}
else
{
lean_object* v_reuseFailAlloc_394_; 
v_reuseFailAlloc_394_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_394_, 0, v_a_388_);
v___x_393_ = v_reuseFailAlloc_394_;
goto v_reusejp_392_;
}
v_reusejp_392_:
{
return v___x_393_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder___boxed(lean_object* v_dir_396_, lean_object* v_a_397_){
_start:
{
lean_object* v_res_398_; 
v_res_398_ = lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder(v_dir_396_);
return v_res_398_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1(lean_object* v_n_399_, lean_object* v_as_400_, lean_object* v_lo_401_, lean_object* v_hi_402_, lean_object* v_w_403_, lean_object* v_hlo_404_, lean_object* v_hhi_405_){
_start:
{
lean_object* v___x_406_; 
v___x_406_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg(v_n_399_, v_as_400_, v_lo_401_, v_hi_402_);
return v___x_406_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___boxed(lean_object* v_n_407_, lean_object* v_as_408_, lean_object* v_lo_409_, lean_object* v_hi_410_, lean_object* v_w_411_, lean_object* v_hlo_412_, lean_object* v_hhi_413_){
_start:
{
lean_object* v_res_414_; 
v_res_414_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1(v_n_407_, v_as_408_, v_lo_409_, v_hi_410_, v_w_411_, v_hlo_412_, v_hhi_413_);
lean_dec(v_hi_410_);
lean_dec(v_n_407_);
return v_res_414_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1(lean_object* v_n_415_, lean_object* v_lo_416_, lean_object* v_hi_417_, lean_object* v_hhi_418_, lean_object* v_pivot_419_, lean_object* v_as_420_, lean_object* v_i_421_, lean_object* v_k_422_, lean_object* v_ilo_423_, lean_object* v_ik_424_, lean_object* v_w_425_){
_start:
{
lean_object* v___x_426_; 
v___x_426_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1___redArg(v_hi_417_, v_pivot_419_, v_as_420_, v_i_421_, v_k_422_);
return v___x_426_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1___boxed(lean_object* v_n_427_, lean_object* v_lo_428_, lean_object* v_hi_429_, lean_object* v_hhi_430_, lean_object* v_pivot_431_, lean_object* v_as_432_, lean_object* v_i_433_, lean_object* v_k_434_, lean_object* v_ilo_435_, lean_object* v_ik_436_, lean_object* v_w_437_){
_start:
{
lean_object* v_res_438_; 
v_res_438_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1_spec__1(v_n_427_, v_lo_428_, v_hi_429_, v_hhi_430_, v_pivot_431_, v_as_432_, v_i_433_, v_k_434_, v_ilo_435_, v_ik_436_, v_w_437_);
lean_dec_ref(v_pivot_431_);
lean_dec(v_hi_429_);
lean_dec(v_lo_428_);
lean_dec(v_n_427_);
return v_res_438_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_job(lean_object* v_block_441_, lean_object* v_dir_442_){
_start:
{
lean_object* v_module_443_; lean_object* v_job_444_; lean_object* v_output_445_; lean_object* v___y_447_; lean_object* v___y_459_; 
v_module_443_ = lean_ctor_get(v_block_441_, 1);
lean_inc_ref(v_module_443_);
v_job_444_ = lean_ctor_get(v_block_441_, 10);
lean_inc(v_job_444_);
v_output_445_ = lean_ctor_get(v_block_441_, 11);
lean_inc_ref(v_output_445_);
lean_dec_ref(v_block_441_);
if (lean_obj_tag(v_output_445_) == 0)
{
lean_object* v___x_463_; uint8_t v_isShared_464_; uint8_t v_isSharedCheck_468_; 
v_isSharedCheck_468_ = !lean_is_exclusive(v_output_445_);
if (v_isSharedCheck_468_ == 0)
{
lean_object* v_unused_469_; 
v_unused_469_ = lean_ctor_get(v_output_445_, 0);
lean_dec(v_unused_469_);
v___x_463_ = v_output_445_;
v_isShared_464_ = v_isSharedCheck_468_;
goto v_resetjp_462_;
}
else
{
lean_dec(v_output_445_);
v___x_463_ = lean_box(0);
v_isShared_464_ = v_isSharedCheck_468_;
goto v_resetjp_462_;
}
v_resetjp_462_:
{
lean_object* v___x_466_; 
if (v_isShared_464_ == 0)
{
lean_ctor_set_tag(v___x_463_, 1);
lean_ctor_set(v___x_463_, 0, v_dir_442_);
v___x_466_ = v___x_463_;
goto v_reusejp_465_;
}
else
{
lean_object* v_reuseFailAlloc_467_; 
v_reuseFailAlloc_467_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_467_, 0, v_dir_442_);
v___x_466_ = v_reuseFailAlloc_467_;
goto v_reusejp_465_;
}
v_reusejp_465_:
{
v___y_447_ = v___x_466_;
goto v___jp_446_;
}
}
}
else
{
lean_object* v_path_470_; lean_object* v___x_471_; 
v_path_470_ = lean_ctor_get(v_output_445_, 0);
lean_inc_ref_n(v_path_470_, 2);
lean_dec_ref_known(v_output_445_, 1);
v___x_471_ = l_System_FilePath_fileName(v_path_470_);
if (lean_obj_tag(v___x_471_) == 0)
{
v___y_459_ = v_path_470_;
goto v___jp_458_;
}
else
{
lean_object* v_val_472_; 
lean_dec_ref(v_path_470_);
v_val_472_ = lean_ctor_get(v___x_471_, 0);
lean_inc(v_val_472_);
lean_dec_ref_known(v___x_471_, 1);
v___y_459_ = v_val_472_;
goto v___jp_458_;
}
}
v___jp_446_:
{
lean_object* v___x_448_; lean_object* v___x_449_; lean_object* v___x_450_; lean_object* v___x_451_; lean_object* v_common_452_; 
v___x_448_ = l_String_toName(v_module_443_);
v___x_449_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Batch_job___closed__0));
v___x_450_ = lean_box(0);
v___x_451_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_451_, 0, v___y_447_);
v_common_452_ = lean_alloc_ctor(0, 7, 0);
lean_ctor_set(v_common_452_, 0, v___x_448_);
lean_ctor_set(v_common_452_, 1, v___x_449_);
lean_ctor_set(v_common_452_, 2, v___x_450_);
lean_ctor_set(v_common_452_, 3, v___x_451_);
lean_ctor_set(v_common_452_, 4, v___x_450_);
lean_ctor_set(v_common_452_, 5, v___x_450_);
lean_ctor_set(v_common_452_, 6, v___x_449_);
if (lean_obj_tag(v_job_444_) == 5)
{
lean_object* v___x_453_; lean_object* v___x_454_; lean_object* v___x_455_; 
v___x_453_ = lean_box(0);
v___x_454_ = lp_leanfran_x2dcpp_Leanfran_Module_Common_json(v_common_452_, v___x_453_);
v___x_455_ = l_Lean_Json_mergeObj(v_job_444_, v___x_454_);
return v___x_455_;
}
else
{
lean_object* v___x_456_; lean_object* v___x_457_; 
lean_dec(v_job_444_);
v___x_456_ = lean_box(0);
v___x_457_ = lp_leanfran_x2dcpp_Leanfran_Module_Common_json(v_common_452_, v___x_456_);
return v___x_457_;
}
}
v___jp_458_:
{
lean_object* v___x_460_; lean_object* v___x_461_; 
v___x_460_ = l_System_FilePath_join(v_dir_442_, v___y_459_);
v___x_461_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_461_, 0, v___x_460_);
v___y_447_ = v___x_461_;
goto v___jp_446_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed(lean_object* v_child_475_){
_start:
{
uint32_t v_exitCode_476_; lean_object* v_command_477_; uint32_t v___y_479_; uint32_t v___x_487_; uint8_t v___x_488_; 
v_exitCode_476_ = lean_ctor_get_uint32(v_child_475_, sizeof(void*)*3);
v_command_477_ = lean_ctor_get(v_child_475_, 2);
lean_inc_ref(v_command_477_);
lean_dec_ref(v_child_475_);
v___x_487_ = 254;
v___x_488_ = lean_uint32_dec_eq(v_exitCode_476_, v___x_487_);
if (v___x_488_ == 0)
{
uint32_t v___x_489_; 
v___x_489_ = 255;
v___y_479_ = v___x_489_;
goto v___jp_478_;
}
else
{
v___y_479_ = v___x_487_;
goto v___jp_478_;
}
v___jp_478_:
{
lean_object* v___x_480_; lean_object* v___x_481_; lean_object* v___x_482_; lean_object* v___x_483_; lean_object* v___x_484_; lean_object* v___x_485_; lean_object* v___x_486_; 
v___x_480_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed___closed__0));
v___x_481_ = lean_string_append(v_command_477_, v___x_480_);
v___x_482_ = lean_uint32_to_nat(v_exitCode_476_);
v___x_483_ = l_Nat_reprFast(v___x_482_);
v___x_484_ = lean_string_append(v___x_481_, v___x_483_);
lean_dec_ref(v___x_483_);
v___x_485_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed___closed__1));
v___x_486_ = lean_alloc_ctor(0, 2, 4);
lean_ctor_set(v___x_486_, 0, v___x_484_);
lean_ctor_set(v___x_486_, 1, v___x_485_);
lean_ctor_set_uint32(v___x_486_, sizeof(void*)*2, v___y_479_);
return v___x_486_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate_spec__0(lean_object* v_stage_490_, lean_object* v_as_491_, size_t v_sz_492_, size_t v_i_493_, lean_object* v_b_494_){
_start:
{
uint8_t v___x_496_; 
v___x_496_ = lean_usize_dec_lt(v_i_493_, v_sz_492_);
if (v___x_496_ == 0)
{
lean_object* v___x_497_; 
lean_dec_ref(v_stage_490_);
v___x_497_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_497_, 0, v_b_494_);
return v___x_497_;
}
else
{
lean_object* v_a_498_; lean_object* v_fst_499_; lean_object* v_snd_500_; lean_object* v___x_501_; lean_object* v___x_502_; lean_object* v___x_503_; 
v_a_498_ = lean_array_uget_borrowed(v_as_491_, v_i_493_);
v_fst_499_ = lean_ctor_get(v_a_498_, 0);
v_snd_500_ = lean_ctor_get(v_a_498_, 1);
lean_inc(v_snd_500_);
v___x_501_ = l_Nat_reprFast(v_snd_500_);
lean_inc_ref(v_stage_490_);
v___x_502_ = l_System_FilePath_join(v_stage_490_, v___x_501_);
lean_inc_ref(v___x_502_);
v___x_503_ = l_IO_FS_createDirAll(v___x_502_);
if (lean_obj_tag(v___x_503_) == 0)
{
lean_object* v___x_504_; lean_object* v___x_505_; size_t v___x_506_; size_t v___x_507_; 
lean_dec_ref_known(v___x_503_, 1);
lean_inc(v_fst_499_);
v___x_504_ = lp_leanfran_x2dcpp_Leanfran_Embed_Batch_job(v_fst_499_, v___x_502_);
v___x_505_ = lean_array_push(v_b_494_, v___x_504_);
v___x_506_ = ((size_t)1ULL);
v___x_507_ = lean_usize_add(v_i_493_, v___x_506_);
v_i_493_ = v___x_507_;
v_b_494_ = v___x_505_;
goto _start;
}
else
{
lean_object* v_a_509_; lean_object* v___x_511_; uint8_t v_isShared_512_; uint8_t v_isSharedCheck_516_; 
lean_dec_ref(v___x_502_);
lean_dec_ref(v_b_494_);
lean_dec_ref(v_stage_490_);
v_a_509_ = lean_ctor_get(v___x_503_, 0);
v_isSharedCheck_516_ = !lean_is_exclusive(v___x_503_);
if (v_isSharedCheck_516_ == 0)
{
v___x_511_ = v___x_503_;
v_isShared_512_ = v_isSharedCheck_516_;
goto v_resetjp_510_;
}
else
{
lean_inc(v_a_509_);
lean_dec(v___x_503_);
v___x_511_ = lean_box(0);
v_isShared_512_ = v_isSharedCheck_516_;
goto v_resetjp_510_;
}
v_resetjp_510_:
{
lean_object* v___x_514_; 
if (v_isShared_512_ == 0)
{
v___x_514_ = v___x_511_;
goto v_reusejp_513_;
}
else
{
lean_object* v_reuseFailAlloc_515_; 
v_reuseFailAlloc_515_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_515_, 0, v_a_509_);
v___x_514_ = v_reuseFailAlloc_515_;
goto v_reusejp_513_;
}
v_reusejp_513_:
{
return v___x_514_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate_spec__0___boxed(lean_object* v_stage_517_, lean_object* v_as_518_, lean_object* v_sz_519_, lean_object* v_i_520_, lean_object* v_b_521_, lean_object* v___y_522_){
_start:
{
size_t v_sz_boxed_523_; size_t v_i_boxed_524_; lean_object* v_res_525_; 
v_sz_boxed_523_ = lean_unbox_usize(v_sz_519_);
lean_dec(v_sz_519_);
v_i_boxed_524_ = lean_unbox_usize(v_i_520_);
lean_dec(v_i_520_);
v_res_525_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate_spec__0(v_stage_517_, v_as_518_, v_sz_boxed_523_, v_i_boxed_524_, v_b_521_);
lean_dec_ref(v_as_518_);
return v_res_525_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__10(void){
_start:
{
lean_object* v___x_537_; lean_object* v___x_538_; lean_object* v___x_539_; lean_object* v___x_540_; 
v___x_537_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__2));
v___x_538_ = lean_unsigned_to_nat(12u);
v___x_539_ = lean_mk_empty_array_with_capacity(v___x_538_);
v___x_540_ = lean_array_push(v___x_539_, v___x_537_);
return v___x_540_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate(lean_object* v_generateArgs_547_, lean_object* v_ctx_548_, lean_object* v_stage_549_, lean_object* v_blocks_550_){
_start:
{
lean_object* v___x_552_; lean_object* v_jobs_553_; lean_object* v___x_554_; size_t v_sz_555_; size_t v___x_556_; lean_object* v___x_557_; 
v___x_552_ = lean_unsigned_to_nat(0u);
v_jobs_553_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__0));
v___x_554_ = l_Array_zipIdx___redArg(v_blocks_550_, v___x_552_);
v_sz_555_ = lean_array_size(v___x_554_);
v___x_556_ = ((size_t)0ULL);
lean_inc_ref(v_stage_549_);
v___x_557_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate_spec__0(v_stage_549_, v___x_554_, v_sz_555_, v___x_556_, v_jobs_553_);
lean_dec_ref(v___x_554_);
if (lean_obj_tag(v___x_557_) == 0)
{
lean_object* v_a_558_; lean_object* v___x_559_; lean_object* v___x_560_; lean_object* v___x_561_; lean_object* v___x_562_; lean_object* v___x_563_; lean_object* v___x_564_; 
v_a_558_ = lean_ctor_get(v___x_557_, 0);
lean_inc(v_a_558_);
lean_dec_ref_known(v___x_557_, 1);
v___x_559_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__1));
v___x_560_ = l_System_FilePath_join(v_stage_549_, v___x_559_);
v___x_561_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_561_, 0, v_a_558_);
v___x_562_ = lean_unsigned_to_nat(80u);
v___x_563_ = l_Lean_Json_pretty(v___x_561_, v___x_562_);
v___x_564_ = l_IO_FS_writeFile(v___x_560_, v___x_563_);
lean_dec_ref(v___x_563_);
if (lean_obj_tag(v___x_564_) == 0)
{
lean_object* v_lang_565_; lean_object* v_workspace_566_; lean_object* v_app_567_; lean_object* v_lake_568_; lean_object* v_csimp_569_; lean_object* v___x_570_; lean_object* v___x_571_; lean_object* v___x_572_; lean_object* v___x_573_; lean_object* v___x_574_; lean_object* v___x_575_; lean_object* v___x_576_; lean_object* v___x_577_; lean_object* v___x_578_; lean_object* v___x_579_; lean_object* v___x_580_; lean_object* v___x_581_; lean_object* v___x_582_; lean_object* v___x_583_; lean_object* v___x_584_; lean_object* v___x_585_; lean_object* v___x_586_; lean_object* v___x_587_; lean_object* v___x_588_; lean_object* v___x_589_; lean_object* v___x_590_; lean_object* v___x_591_; uint8_t v___x_592_; uint8_t v___x_593_; lean_object* v___x_594_; lean_object* v___x_595_; lean_object* v___x_596_; 
lean_dec_ref_known(v___x_564_, 1);
v_lang_565_ = lean_ctor_get(v_ctx_548_, 0);
lean_inc_ref_n(v_lang_565_, 2);
v_workspace_566_ = lean_ctor_get(v_ctx_548_, 4);
lean_inc_ref(v_workspace_566_);
v_app_567_ = lean_ctor_get(v_ctx_548_, 5);
lean_inc_ref(v_app_567_);
v_lake_568_ = lean_ctor_get(v_ctx_548_, 6);
lean_inc_ref_n(v_lake_568_, 2);
v_csimp_569_ = lean_ctor_get(v_ctx_548_, 8);
lean_inc_ref(v_csimp_569_);
lean_dec_ref(v_ctx_548_);
v___x_570_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__3));
v___x_571_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__4));
v___x_572_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__5));
v___x_573_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__6));
v___x_574_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__7));
v___x_575_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__8));
v___x_576_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__9));
v___x_577_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__10, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__10_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__10);
v___x_578_ = lean_array_push(v___x_577_, v_app_567_);
v___x_579_ = lean_array_push(v___x_578_, v___x_570_);
v___x_580_ = lean_array_push(v___x_579_, v_lang_565_);
v___x_581_ = lean_array_push(v___x_580_, v___x_571_);
v___x_582_ = lean_array_push(v___x_581_, v___x_572_);
v___x_583_ = lean_array_push(v___x_582_, v___x_573_);
v___x_584_ = lean_array_push(v___x_583_, v___x_560_);
v___x_585_ = lean_array_push(v___x_584_, v___x_574_);
v___x_586_ = lean_array_push(v___x_585_, v___x_575_);
v___x_587_ = lean_array_push(v___x_586_, v___x_576_);
v___x_588_ = lean_array_push(v___x_587_, v_csimp_569_);
v___x_589_ = l_Array_append___redArg(v___x_588_, v_generateArgs_547_);
v___x_590_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__11));
v___x_591_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_591_, 0, v_workspace_566_);
v___x_592_ = 1;
v___x_593_ = 0;
v___x_594_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_594_, 0, v___x_590_);
lean_ctor_set(v___x_594_, 1, v_lake_568_);
lean_ctor_set(v___x_594_, 2, v___x_589_);
lean_ctor_set(v___x_594_, 3, v___x_591_);
lean_ctor_set(v___x_594_, 4, v_jobs_553_);
lean_ctor_set_uint8(v___x_594_, sizeof(void*)*5, v___x_592_);
lean_ctor_set_uint8(v___x_594_, sizeof(void*)*5 + 1, v___x_593_);
v___x_595_ = lean_box(0);
v___x_596_ = l_IO_Process_output(v___x_594_, v___x_595_);
if (lean_obj_tag(v___x_596_) == 0)
{
lean_object* v_a_597_; lean_object* v___x_599_; uint8_t v_isShared_600_; uint8_t v_isSharedCheck_614_; 
v_a_597_ = lean_ctor_get(v___x_596_, 0);
v_isSharedCheck_614_ = !lean_is_exclusive(v___x_596_);
if (v_isSharedCheck_614_ == 0)
{
v___x_599_ = v___x_596_;
v_isShared_600_ = v_isSharedCheck_614_;
goto v_resetjp_598_;
}
else
{
lean_inc(v_a_597_);
lean_dec(v___x_596_);
v___x_599_ = lean_box(0);
v_isShared_600_ = v_isSharedCheck_614_;
goto v_resetjp_598_;
}
v_resetjp_598_:
{
uint32_t v_exitCode_601_; lean_object* v_stdout_602_; lean_object* v_stderr_603_; lean_object* v___x_604_; lean_object* v___x_605_; lean_object* v___x_606_; lean_object* v___x_607_; lean_object* v___x_608_; lean_object* v___x_609_; lean_object* v___x_610_; lean_object* v___x_612_; 
v_exitCode_601_ = lean_ctor_get_uint32(v_a_597_, sizeof(void*)*2);
v_stdout_602_ = lean_ctor_get(v_a_597_, 0);
lean_inc_ref(v_stdout_602_);
v_stderr_603_ = lean_ctor_get(v_a_597_, 1);
lean_inc_ref(v_stderr_603_);
lean_dec(v_a_597_);
v___x_604_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__12));
v___x_605_ = lean_string_append(v_lake_568_, v___x_604_);
v___x_606_ = lean_string_append(v___x_605_, v_lang_565_);
lean_dec_ref(v_lang_565_);
v___x_607_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__13));
v___x_608_ = lean_string_append(v___x_606_, v___x_607_);
v___x_609_ = lean_alloc_ctor(0, 3, 4);
lean_ctor_set(v___x_609_, 0, v_stdout_602_);
lean_ctor_set(v___x_609_, 1, v_stderr_603_);
lean_ctor_set(v___x_609_, 2, v___x_608_);
lean_ctor_set_uint32(v___x_609_, sizeof(void*)*3, v_exitCode_601_);
v___x_610_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_610_, 0, v___x_609_);
if (v_isShared_600_ == 0)
{
lean_ctor_set(v___x_599_, 0, v___x_610_);
v___x_612_ = v___x_599_;
goto v_reusejp_611_;
}
else
{
lean_object* v_reuseFailAlloc_613_; 
v_reuseFailAlloc_613_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_613_, 0, v___x_610_);
v___x_612_ = v_reuseFailAlloc_613_;
goto v_reusejp_611_;
}
v_reusejp_611_:
{
return v___x_612_;
}
}
}
else
{
lean_object* v_a_615_; lean_object* v___x_617_; uint8_t v_isShared_618_; uint8_t v_isSharedCheck_631_; 
lean_dec_ref(v_lang_565_);
v_a_615_ = lean_ctor_get(v___x_596_, 0);
v_isSharedCheck_631_ = !lean_is_exclusive(v___x_596_);
if (v_isSharedCheck_631_ == 0)
{
v___x_617_ = v___x_596_;
v_isShared_618_ = v_isSharedCheck_631_;
goto v_resetjp_616_;
}
else
{
lean_inc(v_a_615_);
lean_dec(v___x_596_);
v___x_617_ = lean_box(0);
v_isShared_618_ = v_isSharedCheck_631_;
goto v_resetjp_616_;
}
v_resetjp_616_:
{
lean_object* v___x_619_; lean_object* v___x_620_; lean_object* v___x_621_; lean_object* v___x_622_; lean_object* v___x_623_; lean_object* v___x_624_; lean_object* v___x_625_; lean_object* v___x_626_; lean_object* v___x_627_; lean_object* v___x_629_; 
v___x_619_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__14));
v___x_620_ = lean_string_append(v___x_619_, v_lake_568_);
lean_dec_ref(v_lake_568_);
v___x_621_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__15));
v___x_622_ = lean_string_append(v___x_620_, v___x_621_);
v___x_623_ = lean_io_error_to_string(v_a_615_);
v___x_624_ = lean_string_append(v___x_622_, v___x_623_);
lean_dec_ref(v___x_623_);
v___x_625_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed___closed__1));
v___x_626_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_624_, v___x_625_);
v___x_627_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_627_, 0, v___x_626_);
if (v_isShared_618_ == 0)
{
lean_ctor_set_tag(v___x_617_, 0);
lean_ctor_set(v___x_617_, 0, v___x_627_);
v___x_629_ = v___x_617_;
goto v_reusejp_628_;
}
else
{
lean_object* v_reuseFailAlloc_630_; 
v_reuseFailAlloc_630_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_630_, 0, v___x_627_);
v___x_629_ = v_reuseFailAlloc_630_;
goto v_reusejp_628_;
}
v_reusejp_628_:
{
return v___x_629_;
}
}
}
}
else
{
lean_object* v_a_632_; lean_object* v___x_634_; uint8_t v_isShared_635_; uint8_t v_isSharedCheck_639_; 
lean_dec_ref(v___x_560_);
lean_dec_ref(v_ctx_548_);
v_a_632_ = lean_ctor_get(v___x_564_, 0);
v_isSharedCheck_639_ = !lean_is_exclusive(v___x_564_);
if (v_isSharedCheck_639_ == 0)
{
v___x_634_ = v___x_564_;
v_isShared_635_ = v_isSharedCheck_639_;
goto v_resetjp_633_;
}
else
{
lean_inc(v_a_632_);
lean_dec(v___x_564_);
v___x_634_ = lean_box(0);
v_isShared_635_ = v_isSharedCheck_639_;
goto v_resetjp_633_;
}
v_resetjp_633_:
{
lean_object* v___x_637_; 
if (v_isShared_635_ == 0)
{
v___x_637_ = v___x_634_;
goto v_reusejp_636_;
}
else
{
lean_object* v_reuseFailAlloc_638_; 
v_reuseFailAlloc_638_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_638_, 0, v_a_632_);
v___x_637_ = v_reuseFailAlloc_638_;
goto v_reusejp_636_;
}
v_reusejp_636_:
{
return v___x_637_;
}
}
}
}
else
{
lean_object* v_a_640_; lean_object* v___x_642_; uint8_t v_isShared_643_; uint8_t v_isSharedCheck_647_; 
lean_dec_ref(v_stage_549_);
lean_dec_ref(v_ctx_548_);
v_a_640_ = lean_ctor_get(v___x_557_, 0);
v_isSharedCheck_647_ = !lean_is_exclusive(v___x_557_);
if (v_isSharedCheck_647_ == 0)
{
v___x_642_ = v___x_557_;
v_isShared_643_ = v_isSharedCheck_647_;
goto v_resetjp_641_;
}
else
{
lean_inc(v_a_640_);
lean_dec(v___x_557_);
v___x_642_ = lean_box(0);
v_isShared_643_ = v_isSharedCheck_647_;
goto v_resetjp_641_;
}
v_resetjp_641_:
{
lean_object* v___x_645_; 
if (v_isShared_643_ == 0)
{
v___x_645_ = v___x_642_;
goto v_reusejp_644_;
}
else
{
lean_object* v_reuseFailAlloc_646_; 
v_reuseFailAlloc_646_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_646_, 0, v_a_640_);
v___x_645_ = v_reuseFailAlloc_646_;
goto v_reusejp_644_;
}
v_reusejp_644_:
{
return v___x_645_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___boxed(lean_object* v_generateArgs_648_, lean_object* v_ctx_649_, lean_object* v_stage_650_, lean_object* v_blocks_651_, lean_object* v_a_652_){
_start:
{
lean_object* v_res_653_; 
v_res_653_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate(v_generateArgs_648_, v_ctx_649_, v_stage_650_, v_blocks_651_);
lean_dec_ref(v_generateArgs_648_);
return v_res_653_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_run_spec__0(lean_object* v_a_654_, lean_object* v_a_655_, lean_object* v_a_656_, lean_object* v_reportsSkipped_657_, lean_object* v_as_658_, size_t v_sz_659_, size_t v_i_660_, lean_object* v_b_661_){
_start:
{
uint8_t v___x_663_; 
v___x_663_ = lean_usize_dec_lt(v_i_660_, v_sz_659_);
if (v___x_663_ == 0)
{
lean_object* v___x_664_; 
lean_dec_ref(v_reportsSkipped_657_);
lean_dec_ref(v_a_656_);
lean_dec_ref(v_a_655_);
v___x_664_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_664_, 0, v_b_661_);
return v___x_664_;
}
else
{
lean_object* v_a_665_; lean_object* v_fst_666_; lean_object* v_snd_667_; lean_object* v_snd_668_; lean_object* v___x_670_; uint8_t v_isShared_671_; uint8_t v_isSharedCheck_749_; 
v_a_665_ = lean_array_uget_borrowed(v_as_658_, v_i_660_);
v_fst_666_ = lean_ctor_get(v_a_665_, 0);
v_snd_667_ = lean_ctor_get(v_a_665_, 1);
v_snd_668_ = lean_ctor_get(v_b_661_, 1);
v_isSharedCheck_749_ = !lean_is_exclusive(v_b_661_);
if (v_isSharedCheck_749_ == 0)
{
lean_object* v_unused_750_; 
v_unused_750_ = lean_ctor_get(v_b_661_, 0);
lean_dec(v_unused_750_);
v___x_670_ = v_b_661_;
v_isShared_671_ = v_isSharedCheck_749_;
goto v_resetjp_669_;
}
else
{
lean_inc(v_snd_668_);
lean_dec(v_b_661_);
v___x_670_ = lean_box(0);
v_isShared_671_ = v_isSharedCheck_749_;
goto v_resetjp_669_;
}
v_resetjp_669_:
{
lean_object* v___x_672_; uint8_t v___x_673_; 
v___x_672_ = lean_array_get_size(v_a_654_);
v___x_673_ = lean_nat_dec_lt(v_snd_667_, v___x_672_);
if (v___x_673_ == 0)
{
lean_object* v___x_674_; lean_object* v___x_675_; lean_object* v___x_676_; lean_object* v___x_678_; 
lean_dec_ref(v_reportsSkipped_657_);
lean_dec_ref(v_a_656_);
v___x_674_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed(v_a_655_);
v___x_675_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_675_, 0, v___x_674_);
v___x_676_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_676_, 0, v___x_675_);
if (v_isShared_671_ == 0)
{
lean_ctor_set(v___x_670_, 0, v___x_676_);
v___x_678_ = v___x_670_;
goto v_reusejp_677_;
}
else
{
lean_object* v_reuseFailAlloc_680_; 
v_reuseFailAlloc_680_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_680_, 0, v___x_676_);
lean_ctor_set(v_reuseFailAlloc_680_, 1, v_snd_668_);
v___x_678_ = v_reuseFailAlloc_680_;
goto v_reusejp_677_;
}
v_reusejp_677_:
{
lean_object* v___x_679_; 
v___x_679_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_679_, 0, v___x_678_);
return v___x_679_;
}
}
else
{
lean_object* v___x_681_; lean_object* v_error_682_; 
v___x_681_ = lean_array_fget_borrowed(v_a_654_, v_snd_667_);
v_error_682_ = lean_ctor_get(v___x_681_, 5);
lean_inc(v_error_682_);
if (lean_obj_tag(v_error_682_) == 1)
{
lean_object* v_val_683_; lean_object* v___x_685_; uint8_t v_isShared_686_; uint8_t v_isSharedCheck_709_; 
lean_dec_ref(v_reportsSkipped_657_);
lean_dec_ref(v_a_656_);
lean_dec_ref(v_a_655_);
v_val_683_ = lean_ctor_get(v_error_682_, 0);
v_isSharedCheck_709_ = !lean_is_exclusive(v_error_682_);
if (v_isSharedCheck_709_ == 0)
{
v___x_685_ = v_error_682_;
v_isShared_686_ = v_isSharedCheck_709_;
goto v_resetjp_684_;
}
else
{
lean_inc(v_val_683_);
lean_dec(v_error_682_);
v___x_685_ = lean_box(0);
v_isShared_686_ = v_isSharedCheck_709_;
goto v_resetjp_684_;
}
v_resetjp_684_:
{
lean_object* v_code_687_; lean_object* v_message_688_; uint32_t v___y_690_; lean_object* v___x_705_; uint8_t v___x_706_; 
v_code_687_ = lean_ctor_get(v_val_683_, 0);
lean_inc(v_code_687_);
v_message_688_ = lean_ctor_get(v_val_683_, 1);
lean_inc_ref(v_message_688_);
lean_dec(v_val_683_);
v___x_705_ = lean_unsigned_to_nat(254u);
v___x_706_ = lean_nat_dec_eq(v_code_687_, v___x_705_);
lean_dec(v_code_687_);
if (v___x_706_ == 0)
{
uint32_t v___x_707_; 
v___x_707_ = 255;
v___y_690_ = v___x_707_;
goto v___jp_689_;
}
else
{
uint32_t v___x_708_; 
v___x_708_ = 254;
v___y_690_ = v___x_708_;
goto v___jp_689_;
}
v___jp_689_:
{
lean_object* v_name_691_; lean_object* v___x_692_; lean_object* v___x_693_; lean_object* v___x_694_; lean_object* v___x_695_; lean_object* v___x_696_; lean_object* v___x_697_; lean_object* v___x_699_; 
v_name_691_ = lean_ctor_get(v_fst_666_, 0);
v___x_692_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate___closed__15));
lean_inc_ref(v_name_691_);
v___x_693_ = lean_string_append(v_name_691_, v___x_692_);
v___x_694_ = lean_string_append(v___x_693_, v_message_688_);
lean_dec_ref(v_message_688_);
v___x_695_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed___closed__1));
v___x_696_ = lean_alloc_ctor(0, 2, 4);
lean_ctor_set(v___x_696_, 0, v___x_694_);
lean_ctor_set(v___x_696_, 1, v___x_695_);
lean_ctor_set_uint32(v___x_696_, sizeof(void*)*2, v___y_690_);
v___x_697_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_697_, 0, v___x_696_);
if (v_isShared_686_ == 0)
{
lean_ctor_set(v___x_685_, 0, v___x_697_);
v___x_699_ = v___x_685_;
goto v_reusejp_698_;
}
else
{
lean_object* v_reuseFailAlloc_704_; 
v_reuseFailAlloc_704_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_704_, 0, v___x_697_);
v___x_699_ = v_reuseFailAlloc_704_;
goto v_reusejp_698_;
}
v_reusejp_698_:
{
lean_object* v___x_701_; 
if (v_isShared_671_ == 0)
{
lean_ctor_set(v___x_670_, 0, v___x_699_);
v___x_701_ = v___x_670_;
goto v_reusejp_700_;
}
else
{
lean_object* v_reuseFailAlloc_703_; 
v_reuseFailAlloc_703_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_703_, 0, v___x_699_);
lean_ctor_set(v_reuseFailAlloc_703_, 1, v_snd_668_);
v___x_701_ = v_reuseFailAlloc_703_;
goto v_reusejp_700_;
}
v_reusejp_700_:
{
lean_object* v___x_702_; 
v___x_702_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_702_, 0, v___x_701_);
return v___x_702_;
}
}
}
}
}
else
{
lean_object* v_skipped_710_; lean_object* v___x_711_; lean_object* v___x_735_; uint8_t v___x_736_; 
lean_dec(v_error_682_);
v_skipped_710_ = lean_ctor_get(v___x_681_, 4);
v___x_711_ = lean_box(0);
lean_inc_ref(v_reportsSkipped_657_);
lean_inc(v_fst_666_);
v___x_735_ = lean_apply_1(v_reportsSkipped_657_, v_fst_666_);
v___x_736_ = lean_unbox(v___x_735_);
if (v___x_736_ == 0)
{
goto v___jp_712_;
}
else
{
lean_object* v___x_737_; size_t v_sz_738_; size_t v___x_739_; lean_object* v___x_740_; 
v___x_737_ = lean_box(0);
v_sz_738_ = lean_array_size(v_skipped_710_);
v___x_739_ = ((size_t)0ULL);
v___x_740_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__1(v_skipped_710_, v_sz_738_, v___x_739_, v___x_737_);
if (lean_obj_tag(v___x_740_) == 0)
{
lean_dec_ref_known(v___x_740_, 1);
goto v___jp_712_;
}
else
{
lean_object* v_a_741_; lean_object* v___x_743_; uint8_t v_isShared_744_; uint8_t v_isSharedCheck_748_; 
lean_del_object(v___x_670_);
lean_dec(v_snd_668_);
lean_dec_ref(v_reportsSkipped_657_);
lean_dec_ref(v_a_656_);
lean_dec_ref(v_a_655_);
v_a_741_ = lean_ctor_get(v___x_740_, 0);
v_isSharedCheck_748_ = !lean_is_exclusive(v___x_740_);
if (v_isSharedCheck_748_ == 0)
{
v___x_743_ = v___x_740_;
v_isShared_744_ = v_isSharedCheck_748_;
goto v_resetjp_742_;
}
else
{
lean_inc(v_a_741_);
lean_dec(v___x_740_);
v___x_743_ = lean_box(0);
v_isShared_744_ = v_isSharedCheck_748_;
goto v_resetjp_742_;
}
v_resetjp_742_:
{
lean_object* v___x_746_; 
if (v_isShared_744_ == 0)
{
v___x_746_ = v___x_743_;
goto v_reusejp_745_;
}
else
{
lean_object* v_reuseFailAlloc_747_; 
v_reuseFailAlloc_747_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_747_, 0, v_a_741_);
v___x_746_ = v_reuseFailAlloc_747_;
goto v_reusejp_745_;
}
v_reusejp_745_:
{
return v___x_746_;
}
}
}
}
v___jp_712_:
{
lean_object* v___x_713_; lean_object* v___x_714_; lean_object* v___x_715_; 
lean_inc(v_snd_667_);
v___x_713_ = l_Nat_reprFast(v_snd_667_);
lean_inc_ref(v_a_656_);
v___x_714_ = l_System_FilePath_join(v_a_656_, v___x_713_);
lean_inc_ref(v___x_714_);
v___x_715_ = lp_leanfran_x2dcpp_Leanfran_Embed_Batch_filesUnder(v___x_714_);
if (lean_obj_tag(v___x_715_) == 0)
{
lean_object* v_a_716_; lean_object* v_name_717_; lean_object* v_data_718_; lean_object* v___x_719_; lean_object* v___x_720_; lean_object* v___x_722_; 
v_a_716_ = lean_ctor_get(v___x_715_, 0);
lean_inc(v_a_716_);
lean_dec_ref_known(v___x_715_, 1);
v_name_717_ = lean_ctor_get(v_fst_666_, 0);
v_data_718_ = lean_ctor_get(v___x_681_, 6);
lean_inc(v_data_718_);
lean_inc_ref(v_name_717_);
v___x_719_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_719_, 0, v_name_717_);
lean_ctor_set(v___x_719_, 1, v___x_714_);
lean_ctor_set(v___x_719_, 2, v_a_716_);
lean_ctor_set(v___x_719_, 3, v_data_718_);
v___x_720_ = lean_array_push(v_snd_668_, v___x_719_);
if (v_isShared_671_ == 0)
{
lean_ctor_set(v___x_670_, 1, v___x_720_);
lean_ctor_set(v___x_670_, 0, v___x_711_);
v___x_722_ = v___x_670_;
goto v_reusejp_721_;
}
else
{
lean_object* v_reuseFailAlloc_726_; 
v_reuseFailAlloc_726_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_726_, 0, v___x_711_);
lean_ctor_set(v_reuseFailAlloc_726_, 1, v___x_720_);
v___x_722_ = v_reuseFailAlloc_726_;
goto v_reusejp_721_;
}
v_reusejp_721_:
{
size_t v___x_723_; size_t v___x_724_; 
v___x_723_ = ((size_t)1ULL);
v___x_724_ = lean_usize_add(v_i_660_, v___x_723_);
v_i_660_ = v___x_724_;
v_b_661_ = v___x_722_;
goto _start;
}
}
else
{
lean_object* v_a_727_; lean_object* v___x_729_; uint8_t v_isShared_730_; uint8_t v_isSharedCheck_734_; 
lean_dec_ref(v___x_714_);
lean_del_object(v___x_670_);
lean_dec(v_snd_668_);
lean_dec_ref(v_reportsSkipped_657_);
lean_dec_ref(v_a_656_);
lean_dec_ref(v_a_655_);
v_a_727_ = lean_ctor_get(v___x_715_, 0);
v_isSharedCheck_734_ = !lean_is_exclusive(v___x_715_);
if (v_isSharedCheck_734_ == 0)
{
v___x_729_ = v___x_715_;
v_isShared_730_ = v_isSharedCheck_734_;
goto v_resetjp_728_;
}
else
{
lean_inc(v_a_727_);
lean_dec(v___x_715_);
v___x_729_ = lean_box(0);
v_isShared_730_ = v_isSharedCheck_734_;
goto v_resetjp_728_;
}
v_resetjp_728_:
{
lean_object* v___x_732_; 
if (v_isShared_730_ == 0)
{
v___x_732_ = v___x_729_;
goto v_reusejp_731_;
}
else
{
lean_object* v_reuseFailAlloc_733_; 
v_reuseFailAlloc_733_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_733_, 0, v_a_727_);
v___x_732_ = v_reuseFailAlloc_733_;
goto v_reusejp_731_;
}
v_reusejp_731_:
{
return v___x_732_;
}
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_run_spec__0___boxed(lean_object* v_a_751_, lean_object* v_a_752_, lean_object* v_a_753_, lean_object* v_reportsSkipped_754_, lean_object* v_as_755_, lean_object* v_sz_756_, lean_object* v_i_757_, lean_object* v_b_758_, lean_object* v___y_759_){
_start:
{
size_t v_sz_boxed_760_; size_t v_i_boxed_761_; lean_object* v_res_762_; 
v_sz_boxed_760_ = lean_unbox_usize(v_sz_756_);
lean_dec(v_sz_756_);
v_i_boxed_761_ = lean_unbox_usize(v_i_757_);
lean_dec(v_i_757_);
v_res_762_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_run_spec__0(v_a_751_, v_a_752_, v_a_753_, v_reportsSkipped_754_, v_as_755_, v_sz_boxed_760_, v_i_boxed_761_, v_b_758_);
lean_dec_ref(v_as_755_);
lean_dec_ref(v_a_751_);
return v_res_762_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run(lean_object* v_generateArgs_770_, lean_object* v_ctx_771_, lean_object* v_blocks_772_, lean_object* v_reportsSkipped_773_){
_start:
{
lean_object* v___x_775_; lean_object* v___x_776_; uint8_t v___x_777_; 
v___x_775_ = lean_array_get_size(v_blocks_772_);
v___x_776_ = lean_unsigned_to_nat(0u);
v___x_777_ = lean_nat_dec_eq(v___x_775_, v___x_776_);
if (v___x_777_ == 0)
{
lean_object* v___x_778_; lean_object* v_a_779_; lean_object* v___x_780_; lean_object* v___x_781_; 
lean_inc_ref(v_ctx_771_);
v___x_778_ = lp_leanfran_x2dcpp_Leanfran_Embed_Batch_stageDir(v_ctx_771_);
v_a_779_ = lean_ctor_get(v___x_778_, 0);
lean_inc_n(v_a_779_, 2);
lean_dec_ref(v___x_778_);
v___x_780_ = lp_leanfran_x2dcpp_Leanfran_Embed_Batch_order(v_blocks_772_);
lean_inc_ref(v___x_780_);
v___x_781_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_moduleGenerate(v_generateArgs_770_, v_ctx_771_, v_a_779_, v___x_780_);
if (lean_obj_tag(v___x_781_) == 0)
{
lean_object* v_a_782_; lean_object* v___x_784_; uint8_t v_isShared_785_; uint8_t v_isSharedCheck_870_; 
v_a_782_ = lean_ctor_get(v___x_781_, 0);
v_isSharedCheck_870_ = !lean_is_exclusive(v___x_781_);
if (v_isSharedCheck_870_ == 0)
{
v___x_784_ = v___x_781_;
v_isShared_785_ = v_isSharedCheck_870_;
goto v_resetjp_783_;
}
else
{
lean_inc(v_a_782_);
lean_dec(v___x_781_);
v___x_784_ = lean_box(0);
v_isShared_785_ = v_isSharedCheck_870_;
goto v_resetjp_783_;
}
v_resetjp_783_:
{
if (lean_obj_tag(v_a_782_) == 0)
{
lean_object* v_a_786_; lean_object* v___x_788_; uint8_t v_isShared_789_; uint8_t v_isSharedCheck_796_; 
lean_dec_ref(v___x_780_);
lean_dec(v_a_779_);
lean_dec_ref(v_reportsSkipped_773_);
v_a_786_ = lean_ctor_get(v_a_782_, 0);
v_isSharedCheck_796_ = !lean_is_exclusive(v_a_782_);
if (v_isSharedCheck_796_ == 0)
{
v___x_788_ = v_a_782_;
v_isShared_789_ = v_isSharedCheck_796_;
goto v_resetjp_787_;
}
else
{
lean_inc(v_a_786_);
lean_dec(v_a_782_);
v___x_788_ = lean_box(0);
v_isShared_789_ = v_isSharedCheck_796_;
goto v_resetjp_787_;
}
v_resetjp_787_:
{
lean_object* v___x_791_; 
if (v_isShared_789_ == 0)
{
v___x_791_ = v___x_788_;
goto v_reusejp_790_;
}
else
{
lean_object* v_reuseFailAlloc_795_; 
v_reuseFailAlloc_795_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_795_, 0, v_a_786_);
v___x_791_ = v_reuseFailAlloc_795_;
goto v_reusejp_790_;
}
v_reusejp_790_:
{
lean_object* v___x_793_; 
if (v_isShared_785_ == 0)
{
lean_ctor_set(v___x_784_, 0, v___x_791_);
v___x_793_ = v___x_784_;
goto v_reusejp_792_;
}
else
{
lean_object* v_reuseFailAlloc_794_; 
v_reuseFailAlloc_794_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_794_, 0, v___x_791_);
v___x_793_ = v_reuseFailAlloc_794_;
goto v_reusejp_792_;
}
v_reusejp_792_:
{
return v___x_793_;
}
}
}
}
else
{
lean_object* v_a_797_; lean_object* v_stdout_798_; lean_object* v_stderr_799_; uint32_t v_exitCode_800_; lean_object* v___x_859_; uint8_t v___x_860_; 
v_a_797_ = lean_ctor_get(v_a_782_, 0);
lean_inc(v_a_797_);
lean_dec_ref_known(v_a_782_, 1);
v_stdout_798_ = lean_ctor_get(v_a_797_, 0);
v_stderr_799_ = lean_ctor_get(v_a_797_, 1);
v_exitCode_800_ = lean_ctor_get_uint32(v_a_797_, sizeof(void*)*3);
v___x_859_ = lean_string_utf8_byte_size(v_stderr_799_);
v___x_860_ = lean_nat_dec_eq(v___x_859_, v___x_776_);
if (v___x_860_ == 0)
{
lean_object* v___x_861_; 
lean_inc_ref(v_stderr_799_);
v___x_861_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v_stderr_799_);
if (lean_obj_tag(v___x_861_) == 0)
{
lean_dec_ref_known(v___x_861_, 1);
goto v___jp_801_;
}
else
{
lean_object* v_a_862_; lean_object* v___x_864_; uint8_t v_isShared_865_; uint8_t v_isSharedCheck_869_; 
lean_dec(v_a_797_);
lean_del_object(v___x_784_);
lean_dec_ref(v___x_780_);
lean_dec(v_a_779_);
lean_dec_ref(v_reportsSkipped_773_);
v_a_862_ = lean_ctor_get(v___x_861_, 0);
v_isSharedCheck_869_ = !lean_is_exclusive(v___x_861_);
if (v_isSharedCheck_869_ == 0)
{
v___x_864_ = v___x_861_;
v_isShared_865_ = v_isSharedCheck_869_;
goto v_resetjp_863_;
}
else
{
lean_inc(v_a_862_);
lean_dec(v___x_861_);
v___x_864_ = lean_box(0);
v_isShared_865_ = v_isSharedCheck_869_;
goto v_resetjp_863_;
}
v_resetjp_863_:
{
lean_object* v___x_867_; 
if (v_isShared_865_ == 0)
{
v___x_867_ = v___x_864_;
goto v_reusejp_866_;
}
else
{
lean_object* v_reuseFailAlloc_868_; 
v_reuseFailAlloc_868_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_868_, 0, v_a_862_);
v___x_867_ = v_reuseFailAlloc_868_;
goto v_reusejp_866_;
}
v_reusejp_866_:
{
return v___x_867_;
}
}
}
}
else
{
goto v___jp_801_;
}
v___jp_801_:
{
lean_object* v___x_802_; 
lean_inc_ref(v_stdout_798_);
v___x_802_ = lp_leanfran_x2dcpp_Leanfran_Module_readSummaries(v_stdout_798_);
if (lean_obj_tag(v___x_802_) == 0)
{
lean_object* v___x_804_; uint8_t v_isShared_805_; uint8_t v_isSharedCheck_813_; 
lean_dec_ref(v___x_780_);
lean_dec(v_a_779_);
lean_dec_ref(v_reportsSkipped_773_);
v_isSharedCheck_813_ = !lean_is_exclusive(v___x_802_);
if (v_isSharedCheck_813_ == 0)
{
lean_object* v_unused_814_; 
v_unused_814_ = lean_ctor_get(v___x_802_, 0);
lean_dec(v_unused_814_);
v___x_804_ = v___x_802_;
v_isShared_805_ = v_isSharedCheck_813_;
goto v_resetjp_803_;
}
else
{
lean_dec(v___x_802_);
v___x_804_ = lean_box(0);
v_isShared_805_ = v_isSharedCheck_813_;
goto v_resetjp_803_;
}
v_resetjp_803_:
{
lean_object* v___x_806_; lean_object* v___x_808_; 
v___x_806_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed(v_a_797_);
if (v_isShared_805_ == 0)
{
lean_ctor_set(v___x_804_, 0, v___x_806_);
v___x_808_ = v___x_804_;
goto v_reusejp_807_;
}
else
{
lean_object* v_reuseFailAlloc_812_; 
v_reuseFailAlloc_812_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_812_, 0, v___x_806_);
v___x_808_ = v_reuseFailAlloc_812_;
goto v_reusejp_807_;
}
v_reusejp_807_:
{
lean_object* v___x_810_; 
if (v_isShared_785_ == 0)
{
lean_ctor_set(v___x_784_, 0, v___x_808_);
v___x_810_ = v___x_784_;
goto v_reusejp_809_;
}
else
{
lean_object* v_reuseFailAlloc_811_; 
v_reuseFailAlloc_811_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_811_, 0, v___x_808_);
v___x_810_ = v_reuseFailAlloc_811_;
goto v_reusejp_809_;
}
v_reusejp_809_:
{
return v___x_810_;
}
}
}
}
else
{
lean_object* v_a_815_; lean_object* v___x_817_; uint8_t v_isShared_818_; uint8_t v_isSharedCheck_858_; 
lean_del_object(v___x_784_);
v_a_815_ = lean_ctor_get(v___x_802_, 0);
v_isSharedCheck_858_ = !lean_is_exclusive(v___x_802_);
if (v_isSharedCheck_858_ == 0)
{
v___x_817_ = v___x_802_;
v_isShared_818_ = v_isSharedCheck_858_;
goto v_resetjp_816_;
}
else
{
lean_inc(v_a_815_);
lean_dec(v___x_802_);
v___x_817_ = lean_box(0);
v_isShared_818_ = v_isSharedCheck_858_;
goto v_resetjp_816_;
}
v_resetjp_816_:
{
lean_object* v___x_819_; lean_object* v___x_820_; size_t v_sz_821_; size_t v___x_822_; lean_object* v___x_823_; 
v___x_819_ = l_Array_zipIdx___redArg(v___x_780_, v___x_776_);
v___x_820_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__1));
v_sz_821_ = lean_array_size(v___x_819_);
v___x_822_ = ((size_t)0ULL);
lean_inc(v_a_797_);
v___x_823_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Batch_run_spec__0(v_a_815_, v_a_797_, v_a_779_, v_reportsSkipped_773_, v___x_819_, v_sz_821_, v___x_822_, v___x_820_);
lean_dec_ref(v___x_819_);
lean_dec(v_a_815_);
if (lean_obj_tag(v___x_823_) == 0)
{
lean_object* v_a_824_; lean_object* v___x_826_; uint8_t v_isShared_827_; uint8_t v_isSharedCheck_849_; 
v_a_824_ = lean_ctor_get(v___x_823_, 0);
v_isSharedCheck_849_ = !lean_is_exclusive(v___x_823_);
if (v_isSharedCheck_849_ == 0)
{
v___x_826_ = v___x_823_;
v_isShared_827_ = v_isSharedCheck_849_;
goto v_resetjp_825_;
}
else
{
lean_inc(v_a_824_);
lean_dec(v___x_823_);
v___x_826_ = lean_box(0);
v_isShared_827_ = v_isSharedCheck_849_;
goto v_resetjp_825_;
}
v_resetjp_825_:
{
lean_object* v_fst_828_; 
v_fst_828_ = lean_ctor_get(v_a_824_, 0);
if (lean_obj_tag(v_fst_828_) == 0)
{
lean_object* v_snd_829_; uint32_t v___x_830_; uint8_t v___x_831_; 
v_snd_829_ = lean_ctor_get(v_a_824_, 1);
lean_inc(v_snd_829_);
lean_dec(v_a_824_);
v___x_830_ = 0;
v___x_831_ = lean_uint32_dec_eq(v_exitCode_800_, v___x_830_);
if (v___x_831_ == 0)
{
lean_object* v___x_832_; lean_object* v___x_834_; 
lean_dec(v_snd_829_);
v___x_832_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Batch_0__Leanfran_Embed_Batch_Run_failed(v_a_797_);
if (v_isShared_818_ == 0)
{
lean_ctor_set_tag(v___x_817_, 0);
lean_ctor_set(v___x_817_, 0, v___x_832_);
v___x_834_ = v___x_817_;
goto v_reusejp_833_;
}
else
{
lean_object* v_reuseFailAlloc_838_; 
v_reuseFailAlloc_838_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_838_, 0, v___x_832_);
v___x_834_ = v_reuseFailAlloc_838_;
goto v_reusejp_833_;
}
v_reusejp_833_:
{
lean_object* v___x_836_; 
if (v_isShared_827_ == 0)
{
lean_ctor_set(v___x_826_, 0, v___x_834_);
v___x_836_ = v___x_826_;
goto v_reusejp_835_;
}
else
{
lean_object* v_reuseFailAlloc_837_; 
v_reuseFailAlloc_837_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_837_, 0, v___x_834_);
v___x_836_ = v_reuseFailAlloc_837_;
goto v_reusejp_835_;
}
v_reusejp_835_:
{
return v___x_836_;
}
}
}
else
{
lean_object* v___x_840_; 
lean_dec(v_a_797_);
if (v_isShared_818_ == 0)
{
lean_ctor_set(v___x_817_, 0, v_snd_829_);
v___x_840_ = v___x_817_;
goto v_reusejp_839_;
}
else
{
lean_object* v_reuseFailAlloc_844_; 
v_reuseFailAlloc_844_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_844_, 0, v_snd_829_);
v___x_840_ = v_reuseFailAlloc_844_;
goto v_reusejp_839_;
}
v_reusejp_839_:
{
lean_object* v___x_842_; 
if (v_isShared_827_ == 0)
{
lean_ctor_set(v___x_826_, 0, v___x_840_);
v___x_842_ = v___x_826_;
goto v_reusejp_841_;
}
else
{
lean_object* v_reuseFailAlloc_843_; 
v_reuseFailAlloc_843_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_843_, 0, v___x_840_);
v___x_842_ = v_reuseFailAlloc_843_;
goto v_reusejp_841_;
}
v_reusejp_841_:
{
return v___x_842_;
}
}
}
}
else
{
lean_object* v_val_845_; lean_object* v___x_847_; 
lean_inc_ref(v_fst_828_);
lean_dec(v_a_824_);
lean_del_object(v___x_817_);
lean_dec(v_a_797_);
v_val_845_ = lean_ctor_get(v_fst_828_, 0);
lean_inc(v_val_845_);
lean_dec_ref_known(v_fst_828_, 1);
if (v_isShared_827_ == 0)
{
lean_ctor_set(v___x_826_, 0, v_val_845_);
v___x_847_ = v___x_826_;
goto v_reusejp_846_;
}
else
{
lean_object* v_reuseFailAlloc_848_; 
v_reuseFailAlloc_848_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_848_, 0, v_val_845_);
v___x_847_ = v_reuseFailAlloc_848_;
goto v_reusejp_846_;
}
v_reusejp_846_:
{
return v___x_847_;
}
}
}
}
else
{
lean_object* v_a_850_; lean_object* v___x_852_; uint8_t v_isShared_853_; uint8_t v_isSharedCheck_857_; 
lean_del_object(v___x_817_);
lean_dec(v_a_797_);
v_a_850_ = lean_ctor_get(v___x_823_, 0);
v_isSharedCheck_857_ = !lean_is_exclusive(v___x_823_);
if (v_isSharedCheck_857_ == 0)
{
v___x_852_ = v___x_823_;
v_isShared_853_ = v_isSharedCheck_857_;
goto v_resetjp_851_;
}
else
{
lean_inc(v_a_850_);
lean_dec(v___x_823_);
v___x_852_ = lean_box(0);
v_isShared_853_ = v_isSharedCheck_857_;
goto v_resetjp_851_;
}
v_resetjp_851_:
{
lean_object* v___x_855_; 
if (v_isShared_853_ == 0)
{
v___x_855_ = v___x_852_;
goto v_reusejp_854_;
}
else
{
lean_object* v_reuseFailAlloc_856_; 
v_reuseFailAlloc_856_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_856_, 0, v_a_850_);
v___x_855_ = v_reuseFailAlloc_856_;
goto v_reusejp_854_;
}
v_reusejp_854_:
{
return v___x_855_;
}
}
}
}
}
}
}
}
}
else
{
lean_object* v_a_871_; lean_object* v___x_873_; uint8_t v_isShared_874_; uint8_t v_isSharedCheck_878_; 
lean_dec_ref(v___x_780_);
lean_dec(v_a_779_);
lean_dec_ref(v_reportsSkipped_773_);
v_a_871_ = lean_ctor_get(v___x_781_, 0);
v_isSharedCheck_878_ = !lean_is_exclusive(v___x_781_);
if (v_isSharedCheck_878_ == 0)
{
v___x_873_ = v___x_781_;
v_isShared_874_ = v_isSharedCheck_878_;
goto v_resetjp_872_;
}
else
{
lean_inc(v_a_871_);
lean_dec(v___x_781_);
v___x_873_ = lean_box(0);
v_isShared_874_ = v_isSharedCheck_878_;
goto v_resetjp_872_;
}
v_resetjp_872_:
{
lean_object* v___x_876_; 
if (v_isShared_874_ == 0)
{
v___x_876_ = v___x_873_;
goto v_reusejp_875_;
}
else
{
lean_object* v_reuseFailAlloc_877_; 
v_reuseFailAlloc_877_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_877_, 0, v_a_871_);
v___x_876_ = v_reuseFailAlloc_877_;
goto v_reusejp_875_;
}
v_reusejp_875_:
{
return v___x_876_;
}
}
}
}
else
{
lean_object* v___x_879_; lean_object* v___x_880_; 
lean_dec_ref(v_reportsSkipped_773_);
lean_dec_ref(v_blocks_772_);
lean_dec_ref(v_ctx_771_);
v___x_879_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___closed__2));
v___x_880_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_880_, 0, v___x_879_);
return v___x_880_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run___boxed(lean_object* v_generateArgs_881_, lean_object* v_ctx_882_, lean_object* v_blocks_883_, lean_object* v_reportsSkipped_884_, lean_object* v_a_885_){
_start:
{
lean_object* v_res_886_; 
v_res_886_ = lp_leanfran_x2dcpp_Leanfran_Embed_Batch_run(v_generateArgs_881_, v_ctx_882_, v_blocks_883_, v_reportsSkipped_884_);
lean_dec_ref(v_generateArgs_881_);
return v_res_886_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Types(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_Job(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_Summary(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Batch(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Module_Job(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Module_Summary(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
