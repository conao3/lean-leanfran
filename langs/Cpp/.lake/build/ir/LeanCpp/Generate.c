// Lean compiler output
// Module: LeanCpp.Generate
// Imports: public import Init public meta import Init public import Leanfran.Module public import Leanfran.Names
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
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_string_utf8_next_fast(lean_object*, lean_object*);
uint32_t lean_string_utf8_get_fast(lean_object*, lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Cli_parse_spec__1(lean_object*, lean_object*);
lean_object* lean_string_data(lean_object*);
uint8_t lean_uint32_dec_le(uint32_t, uint32_t);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* l_Lean_stringToMessageData(lean_object*);
lean_object* l_Lean_throwError___at___00Lean_PostprocessTraces_findStoredTrace_spec__0___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t l_System_FilePath_isAbsolute(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_componentString(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_snakeCase(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_generatorVersion___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "1"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_generatorVersion___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_generatorVersion___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_LeanCpp_generatorVersion = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_generatorVersion___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "stderr"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "assert"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "min"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "max"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "NULL"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "EOF"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "I"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "linux"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "unix"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "major"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "minor"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__10_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "errno"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__11_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "stdin"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "stdout"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__13_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "while"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__14_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "xor"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__15_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "xor_eq"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__16_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "final"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__17 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__17_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "override"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__18 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__18_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "import"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__19 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__19_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__20_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "module"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__20 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__20_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__21_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "union"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__21 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__21_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__22_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "unsigned"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__22 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__22_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__23_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "using"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__23 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__23_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__24_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "virtual"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__24 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__24_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__25_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "void"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__25 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__25_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__26_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "volatile"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__26 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__26_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__27_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "wchar_t"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__27 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__27_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__28_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "thread_local"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__28 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__28_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__29_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "throw"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__29 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__29_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__30_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "true"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__30 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__30_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__31_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "try"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__31 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__31_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__32_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "typedef"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__32 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__32_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__33_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "typeid"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__33 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__33_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__34_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "typename"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__34 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__34_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__35_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "static"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__35 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__35_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__36_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "static_assert"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__36 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__36_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__37_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "static_cast"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__37 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__37_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__38_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "struct"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__38 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__38_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__39_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "switch"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__39 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__39_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__40_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "template"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__40 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__40_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__41_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "this"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__41 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__41_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__42_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "register"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__42 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__42_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__43_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "reinterpret_cast"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__43 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__43_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__44_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "requires"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__44 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__44_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__45_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "return"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__45 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__45_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__46_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "short"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__46 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__46_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__47_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "signed"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__47 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__47_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__48_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "sizeof"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__48 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__48_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__49_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "operator"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__49 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__49_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__50_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "or"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__50 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__50_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__51_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "or_eq"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__51 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__51_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__52_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "private"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__52 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__52_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__53_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "protected"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__53 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__53_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__54_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "public"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__54 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__54_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__55_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "mutable"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__55 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__55_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__56_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "namespace"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__56 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__56_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__57_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "new"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__57 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__57_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__58_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "noexcept"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__58 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__58_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__59_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "not"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__59 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__59_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__60_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "not_eq"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__60 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__60_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__61_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "nullptr"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__61 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__61_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__62_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "for"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__62 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__62_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__63_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "friend"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__63 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__63_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__64_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "goto"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__64 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__64_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__65_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "if"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__65 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__65_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__66_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "inline"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__66 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__66_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__67_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "int"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__67 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__67_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__68_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "long"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__68 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__68_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__69_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "else"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__69 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__69_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__70_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "enum"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__70 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__70_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__71_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "explicit"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__71 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__71_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__72_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "export"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__72 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__72_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__73_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "extern"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__73 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__73_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__74_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "false"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__74 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__74_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__75_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "float"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__75 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__75_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__76_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "co_yield"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__76 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__76_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__77_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "decltype"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__77 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__77_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__78_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "default"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__78 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__78_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__79_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "delete"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__79 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__79_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__80_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "do"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__80 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__80_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__81_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "double"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__81 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__81_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__82_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "dynamic_cast"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__82 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__82_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__83_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "consteval"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__83 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__83_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__84_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "constexpr"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__84 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__84_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__85_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "constinit"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__85 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__85_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__86_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "const_cast"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__86 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__86_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__87_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "continue"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__87 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__87_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__88_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "co_await"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__88 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__88_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__89_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "co_return"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__89 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__89_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__90_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "char8_t"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__90 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__90_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__91_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "char16_t"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__91 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__91_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__92_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "char32_t"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__92 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__92_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__93_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "class"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__93 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__93_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__94_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "compl"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__94 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__94_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__95_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "concept"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__95 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__95_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__96_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "const"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__96 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__96_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__97_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "bitand"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__97 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__97_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__98_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "bitor"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__98 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__98_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__99_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "bool"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__99 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__99_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__100_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "break"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__100 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__100_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__101_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "case"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__101 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__101_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__102_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "catch"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__102 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__102_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__103_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "char"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__103 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__103_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__104_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "alignas"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__104 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__104_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__105_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "alignof"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__105 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__105_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__106_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "and"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__106 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__106_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__107_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "and_eq"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__107 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__107_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__108_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "asm"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__108 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__108_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__109_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "auto"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__109 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__109_value;
static const lean_array_object lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__110_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*110, .m_other = 0, .m_tag = 246}, .m_size = 110, .m_capacity = 110, .m_data = {((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__104_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__105_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__106_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__107_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__108_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__109_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__97_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__98_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__99_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__100_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__101_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__102_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__103_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__90_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__91_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__92_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__93_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__94_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__95_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__96_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__83_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__84_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__85_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__86_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__87_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__88_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__89_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__76_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__77_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__78_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__79_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__80_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__81_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__82_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__69_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__70_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__71_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__72_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__73_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__74_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__75_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__62_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__63_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__64_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__65_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__66_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__67_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__68_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__55_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__56_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__57_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__58_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__59_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__60_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__61_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__49_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__50_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__51_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__52_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__53_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__54_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__42_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__43_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__44_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__45_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__46_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__47_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__48_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__35_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__36_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__37_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__38_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__39_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__40_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__41_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__28_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__29_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__30_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__31_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__32_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__33_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__34_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__21_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__22_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__23_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__24_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__25_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__26_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__27_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__14_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__15_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__16_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__17_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__18_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__19_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__20_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__7_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__8_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__9_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__10_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__11_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__12_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__13_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__5_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__110 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__110_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords___closed__110_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_all___at___00List_all___at___00LeanCpp_validIdentifier_spec__0_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_all___at___00List_all___at___00LeanCpp_validIdentifier_spec__0_spec__0___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validIdentifier_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validIdentifier_spec__0___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_validIdentifier___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "__"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_validIdentifier___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_validIdentifier___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_validIdentifier(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_validIdentifier___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validNamespace_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validNamespace_spec__0___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "::"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "std"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "leanfran"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__2_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_validNamespace(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_validNamespace___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_any___at___00LeanCpp_validHeaderPath_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00LeanCpp_validHeaderPath_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00LeanCpp_validHeaderPath_spec__1___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00LeanCpp_validHeaderPath_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00LeanCpp_validHeaderPath_spec__1___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0___redArg(lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ".h"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__1;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = ".hxx"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__2_value;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__3;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = ".hh"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__4_value;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__5;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "/"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = ".hpp"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__7_value;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__8;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_validHeaderPath(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_validBinding___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "#"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_validBinding___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_validBinding___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_validBinding(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_validBinding___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_outputName___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "m_"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_outputName___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_outputName___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_outputName(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp_LeanCpp_instInhabitedOptions_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_LeanCpp_instInhabitedBlockInfo_default___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_instInhabitedOptions_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_instInhabitedOptions_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_LeanCpp_instInhabitedOptions_default = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_instInhabitedOptions_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_LeanCpp_instInhabitedOptions = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_instInhabitedOptions_default___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_generate___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 44, .m_capacity = 44, .m_length = 43, .m_data = "C++ module generator is not yet implemented"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_generate___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_generate___redArg___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_generate___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_generate___redArg___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_generate___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_generate___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_generate(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_generate___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_all___at___00List_all___at___00LeanCpp_validIdentifier_spec__0_spec__0(lean_object* v_x_336_){
_start:
{
if (lean_obj_tag(v_x_336_) == 0)
{
uint8_t v___x_337_; 
v___x_337_ = 1;
return v___x_337_;
}
else
{
lean_object* v_head_338_; lean_object* v_tail_339_; uint32_t v___x_361_; uint32_t v___x_362_; uint8_t v___x_363_; 
v_head_338_ = lean_ctor_get(v_x_336_, 0);
v_tail_339_ = lean_ctor_get(v_x_336_, 1);
v___x_361_ = 97;
v___x_362_ = lean_unbox_uint32(v_head_338_);
v___x_363_ = lean_uint32_dec_le(v___x_361_, v___x_362_);
if (v___x_363_ == 0)
{
goto v___jp_353_;
}
else
{
uint32_t v___x_364_; uint32_t v___x_365_; uint8_t v___x_366_; 
v___x_364_ = 122;
v___x_365_ = lean_unbox_uint32(v_head_338_);
v___x_366_ = lean_uint32_dec_le(v___x_365_, v___x_364_);
if (v___x_366_ == 0)
{
goto v___jp_353_;
}
else
{
v_x_336_ = v_tail_339_;
goto _start;
}
}
v___jp_340_:
{
uint32_t v___x_341_; uint32_t v___x_342_; uint8_t v___x_343_; 
v___x_341_ = 95;
v___x_342_ = lean_unbox_uint32(v_head_338_);
v___x_343_ = lean_uint32_dec_eq(v___x_342_, v___x_341_);
if (v___x_343_ == 0)
{
return v___x_343_;
}
else
{
v_x_336_ = v_tail_339_;
goto _start;
}
}
v___jp_345_:
{
uint32_t v___x_346_; uint32_t v___x_347_; uint8_t v___x_348_; 
v___x_346_ = 48;
v___x_347_ = lean_unbox_uint32(v_head_338_);
v___x_348_ = lean_uint32_dec_le(v___x_346_, v___x_347_);
if (v___x_348_ == 0)
{
goto v___jp_340_;
}
else
{
uint32_t v___x_349_; uint32_t v___x_350_; uint8_t v___x_351_; 
v___x_349_ = 57;
v___x_350_ = lean_unbox_uint32(v_head_338_);
v___x_351_ = lean_uint32_dec_le(v___x_350_, v___x_349_);
if (v___x_351_ == 0)
{
goto v___jp_340_;
}
else
{
v_x_336_ = v_tail_339_;
goto _start;
}
}
}
v___jp_353_:
{
uint32_t v___x_354_; uint32_t v___x_355_; uint8_t v___x_356_; 
v___x_354_ = 65;
v___x_355_ = lean_unbox_uint32(v_head_338_);
v___x_356_ = lean_uint32_dec_le(v___x_354_, v___x_355_);
if (v___x_356_ == 0)
{
goto v___jp_345_;
}
else
{
uint32_t v___x_357_; uint32_t v___x_358_; uint8_t v___x_359_; 
v___x_357_ = 90;
v___x_358_ = lean_unbox_uint32(v_head_338_);
v___x_359_ = lean_uint32_dec_le(v___x_358_, v___x_357_);
if (v___x_359_ == 0)
{
goto v___jp_345_;
}
else
{
v_x_336_ = v_tail_339_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_all___at___00List_all___at___00LeanCpp_validIdentifier_spec__0_spec__0___boxed(lean_object* v_x_368_){
_start:
{
uint8_t v_res_369_; lean_object* v_r_370_; 
v_res_369_ = lp_leanfran_x2dcpp_List_all___at___00List_all___at___00LeanCpp_validIdentifier_spec__0_spec__0(v_x_368_);
lean_dec(v_x_368_);
v_r_370_ = lean_box(v_res_369_);
return v_r_370_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validIdentifier_spec__0(lean_object* v_x_371_){
_start:
{
if (lean_obj_tag(v_x_371_) == 0)
{
uint8_t v___x_372_; 
v___x_372_ = 1;
return v___x_372_;
}
else
{
lean_object* v_head_373_; lean_object* v_tail_374_; uint32_t v___x_396_; uint32_t v___x_397_; uint8_t v___x_398_; 
v_head_373_ = lean_ctor_get(v_x_371_, 0);
v_tail_374_ = lean_ctor_get(v_x_371_, 1);
v___x_396_ = 97;
v___x_397_ = lean_unbox_uint32(v_head_373_);
v___x_398_ = lean_uint32_dec_le(v___x_396_, v___x_397_);
if (v___x_398_ == 0)
{
goto v___jp_388_;
}
else
{
uint32_t v___x_399_; uint32_t v___x_400_; uint8_t v___x_401_; 
v___x_399_ = 122;
v___x_400_ = lean_unbox_uint32(v_head_373_);
v___x_401_ = lean_uint32_dec_le(v___x_400_, v___x_399_);
if (v___x_401_ == 0)
{
goto v___jp_388_;
}
else
{
uint8_t v___x_402_; 
v___x_402_ = lp_leanfran_x2dcpp_List_all___at___00List_all___at___00LeanCpp_validIdentifier_spec__0_spec__0(v_tail_374_);
return v___x_402_;
}
}
v___jp_375_:
{
uint32_t v___x_376_; uint32_t v___x_377_; uint8_t v___x_378_; 
v___x_376_ = 95;
v___x_377_ = lean_unbox_uint32(v_head_373_);
v___x_378_ = lean_uint32_dec_eq(v___x_377_, v___x_376_);
if (v___x_378_ == 0)
{
return v___x_378_;
}
else
{
uint8_t v___x_379_; 
v___x_379_ = lp_leanfran_x2dcpp_List_all___at___00List_all___at___00LeanCpp_validIdentifier_spec__0_spec__0(v_tail_374_);
return v___x_379_;
}
}
v___jp_380_:
{
uint32_t v___x_381_; uint32_t v___x_382_; uint8_t v___x_383_; 
v___x_381_ = 48;
v___x_382_ = lean_unbox_uint32(v_head_373_);
v___x_383_ = lean_uint32_dec_le(v___x_381_, v___x_382_);
if (v___x_383_ == 0)
{
goto v___jp_375_;
}
else
{
uint32_t v___x_384_; uint32_t v___x_385_; uint8_t v___x_386_; 
v___x_384_ = 57;
v___x_385_ = lean_unbox_uint32(v_head_373_);
v___x_386_ = lean_uint32_dec_le(v___x_385_, v___x_384_);
if (v___x_386_ == 0)
{
goto v___jp_375_;
}
else
{
uint8_t v___x_387_; 
v___x_387_ = lp_leanfran_x2dcpp_List_all___at___00List_all___at___00LeanCpp_validIdentifier_spec__0_spec__0(v_tail_374_);
return v___x_387_;
}
}
}
v___jp_388_:
{
uint32_t v___x_389_; uint32_t v___x_390_; uint8_t v___x_391_; 
v___x_389_ = 65;
v___x_390_ = lean_unbox_uint32(v_head_373_);
v___x_391_ = lean_uint32_dec_le(v___x_389_, v___x_390_);
if (v___x_391_ == 0)
{
goto v___jp_380_;
}
else
{
uint32_t v___x_392_; uint32_t v___x_393_; uint8_t v___x_394_; 
v___x_392_ = 90;
v___x_393_ = lean_unbox_uint32(v_head_373_);
v___x_394_ = lean_uint32_dec_le(v___x_393_, v___x_392_);
if (v___x_394_ == 0)
{
goto v___jp_380_;
}
else
{
uint8_t v___x_395_; 
v___x_395_ = lp_leanfran_x2dcpp_List_all___at___00List_all___at___00LeanCpp_validIdentifier_spec__0_spec__0(v_tail_374_);
return v___x_395_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validIdentifier_spec__0___boxed(lean_object* v_x_403_){
_start:
{
uint8_t v_res_404_; lean_object* v_r_405_; 
v_res_404_ = lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validIdentifier_spec__0(v_x_403_);
lean_dec(v_x_403_);
v_r_405_ = lean_box(v_res_404_);
return v_r_405_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_validIdentifier(lean_object* v_s_407_){
_start:
{
uint8_t v___y_409_; uint8_t v___y_410_; uint8_t v___y_414_; uint8_t v___y_415_; uint32_t v___y_416_; uint32_t v___y_417_; lean_object* v___x_419_; 
lean_inc_ref(v_s_407_);
v___x_419_ = lean_string_data(v_s_407_);
if (lean_obj_tag(v___x_419_) == 0)
{
uint8_t v___x_420_; 
lean_dec_ref(v_s_407_);
v___x_420_ = 0;
return v___x_420_;
}
else
{
lean_object* v_head_421_; lean_object* v_tail_422_; uint32_t v___x_456_; uint32_t v___x_457_; uint8_t v___x_458_; 
v_head_421_ = lean_ctor_get(v___x_419_, 0);
lean_inc(v_head_421_);
v_tail_422_ = lean_ctor_get(v___x_419_, 1);
lean_inc(v_tail_422_);
lean_dec_ref_known(v___x_419_, 2);
v___x_456_ = 97;
v___x_457_ = lean_unbox_uint32(v_head_421_);
v___x_458_ = lean_uint32_dec_le(v___x_456_, v___x_457_);
if (v___x_458_ == 0)
{
goto v___jp_449_;
}
else
{
uint32_t v___x_459_; uint32_t v___x_460_; uint8_t v___x_461_; 
v___x_459_ = 122;
v___x_460_ = lean_unbox_uint32(v_head_421_);
v___x_461_ = lean_uint32_dec_le(v___x_460_, v___x_459_);
if (v___x_461_ == 0)
{
goto v___jp_449_;
}
else
{
goto v___jp_423_;
}
}
v___jp_423_:
{
uint8_t v___x_424_; uint8_t v___x_425_; 
v___x_424_ = 0;
v___x_425_ = lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validIdentifier_spec__0(v_tail_422_);
if (v___x_425_ == 0)
{
lean_dec(v_tail_422_);
lean_dec(v_head_421_);
lean_dec_ref(v_s_407_);
return v___x_424_;
}
else
{
lean_object* v___x_426_; lean_object* v___x_427_; lean_object* v___x_428_; lean_object* v___x_429_; lean_object* v___x_430_; lean_object* v___x_431_; uint8_t v___x_432_; 
v___x_426_ = lean_unsigned_to_nat(1u);
v___x_427_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validIdentifier___closed__0));
v___x_428_ = lean_unsigned_to_nat(0u);
v___x_429_ = lean_box(0);
v___x_430_ = l_String_splitOnAux(v_s_407_, v___x_427_, v___x_428_, v___x_428_, v___x_428_, v___x_429_);
v___x_431_ = l_List_lengthTR___redArg(v___x_430_);
lean_dec(v___x_430_);
v___x_432_ = lean_nat_dec_lt(v___x_426_, v___x_431_);
lean_dec(v___x_431_);
if (v___x_432_ == 0)
{
uint32_t v___x_433_; uint32_t v___x_434_; uint8_t v___x_435_; 
v___x_433_ = 95;
v___x_434_ = lean_unbox_uint32(v_head_421_);
lean_dec(v_head_421_);
v___x_435_ = lean_uint32_dec_eq(v___x_434_, v___x_433_);
if (v___x_435_ == 0)
{
lean_dec(v_tail_422_);
v___y_409_ = v___x_425_;
v___y_410_ = v___x_435_;
goto v___jp_408_;
}
else
{
if (lean_obj_tag(v_tail_422_) == 0)
{
lean_dec_ref(v_s_407_);
return v___x_432_;
}
else
{
lean_object* v_head_436_; uint32_t v___x_437_; uint32_t v___x_438_; uint8_t v___x_439_; 
v_head_436_ = lean_ctor_get(v_tail_422_, 0);
lean_inc(v_head_436_);
lean_dec_ref_known(v_tail_422_, 2);
v___x_437_ = 65;
v___x_438_ = lean_unbox_uint32(v_head_436_);
v___x_439_ = lean_uint32_dec_le(v___x_437_, v___x_438_);
if (v___x_439_ == 0)
{
uint32_t v___x_440_; 
v___x_440_ = lean_unbox_uint32(v_head_436_);
lean_dec(v_head_436_);
v___y_414_ = v___x_432_;
v___y_415_ = v___x_425_;
v___y_416_ = v___x_440_;
v___y_417_ = v___x_433_;
goto v___jp_413_;
}
else
{
uint32_t v___x_441_; uint32_t v___x_442_; uint8_t v___x_443_; 
v___x_441_ = 90;
v___x_442_ = lean_unbox_uint32(v_head_436_);
v___x_443_ = lean_uint32_dec_le(v___x_442_, v___x_441_);
if (v___x_443_ == 0)
{
uint32_t v___x_444_; 
v___x_444_ = lean_unbox_uint32(v_head_436_);
lean_dec(v_head_436_);
v___y_414_ = v___x_432_;
v___y_415_ = v___x_425_;
v___y_416_ = v___x_444_;
v___y_417_ = v___x_433_;
goto v___jp_413_;
}
else
{
lean_dec(v_head_436_);
lean_dec_ref(v_s_407_);
return v___x_432_;
}
}
}
}
}
else
{
lean_dec(v_tail_422_);
lean_dec(v_head_421_);
lean_dec_ref(v_s_407_);
return v___x_424_;
}
}
}
v___jp_445_:
{
uint32_t v___x_446_; uint32_t v___x_447_; uint8_t v___x_448_; 
v___x_446_ = 95;
v___x_447_ = lean_unbox_uint32(v_head_421_);
v___x_448_ = lean_uint32_dec_eq(v___x_447_, v___x_446_);
if (v___x_448_ == 0)
{
lean_dec(v_tail_422_);
lean_dec(v_head_421_);
lean_dec_ref(v_s_407_);
return v___x_448_;
}
else
{
goto v___jp_423_;
}
}
v___jp_449_:
{
uint32_t v___x_450_; uint32_t v___x_451_; uint8_t v___x_452_; 
v___x_450_ = 65;
v___x_451_ = lean_unbox_uint32(v_head_421_);
v___x_452_ = lean_uint32_dec_le(v___x_450_, v___x_451_);
if (v___x_452_ == 0)
{
goto v___jp_445_;
}
else
{
uint32_t v___x_453_; uint32_t v___x_454_; uint8_t v___x_455_; 
v___x_453_ = 90;
v___x_454_ = lean_unbox_uint32(v_head_421_);
v___x_455_ = lean_uint32_dec_le(v___x_454_, v___x_453_);
if (v___x_455_ == 0)
{
goto v___jp_445_;
}
else
{
goto v___jp_423_;
}
}
}
}
v___jp_408_:
{
lean_object* v___x_411_; uint8_t v___x_412_; 
v___x_411_ = ((lean_object*)(lp_leanfran_x2dcpp___private_LeanCpp_Generate_0__LeanCpp_cppKeywords));
v___x_412_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Cli_parse_spec__1(v___x_411_, v_s_407_);
lean_dec_ref(v_s_407_);
if (v___x_412_ == 0)
{
return v___y_409_;
}
else
{
return v___y_410_;
}
}
v___jp_413_:
{
uint8_t v___x_418_; 
v___x_418_ = lean_uint32_dec_eq(v___y_416_, v___y_417_);
if (v___x_418_ == 0)
{
v___y_409_ = v___y_415_;
v___y_410_ = v___x_418_;
goto v___jp_408_;
}
else
{
lean_dec_ref(v_s_407_);
return v___y_414_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_validIdentifier___boxed(lean_object* v_s_462_){
_start:
{
uint8_t v_res_463_; lean_object* v_r_464_; 
v_res_463_ = lp_leanfran_x2dcpp_LeanCpp_validIdentifier(v_s_462_);
v_r_464_ = lean_box(v_res_463_);
return v_r_464_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validNamespace_spec__0(lean_object* v_x_465_){
_start:
{
if (lean_obj_tag(v_x_465_) == 0)
{
uint8_t v___x_466_; 
v___x_466_ = 1;
return v___x_466_;
}
else
{
lean_object* v_head_467_; lean_object* v_tail_468_; uint8_t v___x_469_; 
v_head_467_ = lean_ctor_get(v_x_465_, 0);
lean_inc(v_head_467_);
v_tail_468_ = lean_ctor_get(v_x_465_, 1);
lean_inc(v_tail_468_);
lean_dec_ref_known(v_x_465_, 2);
v___x_469_ = lp_leanfran_x2dcpp_LeanCpp_validIdentifier(v_head_467_);
if (v___x_469_ == 0)
{
lean_dec(v_tail_468_);
return v___x_469_;
}
else
{
v_x_465_ = v_tail_468_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validNamespace_spec__0___boxed(lean_object* v_x_471_){
_start:
{
uint8_t v_res_472_; lean_object* v_r_473_; 
v_res_472_ = lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validNamespace_spec__0(v_x_471_);
v_r_473_ = lean_box(v_res_472_);
return v_r_473_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_validNamespace(lean_object* v_s_477_){
_start:
{
lean_object* v___x_478_; lean_object* v___x_479_; uint8_t v___x_480_; 
v___x_478_ = lean_string_utf8_byte_size(v_s_477_);
v___x_479_ = lean_unsigned_to_nat(0u);
v___x_480_ = lean_nat_dec_eq(v___x_478_, v___x_479_);
if (v___x_480_ == 0)
{
lean_object* v___x_481_; lean_object* v___x_482_; lean_object* v___x_483_; 
v___x_481_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__0));
v___x_482_ = lean_box(0);
v___x_483_ = l_String_splitOnAux(v_s_477_, v___x_481_, v___x_479_, v___x_479_, v___x_479_, v___x_482_);
if (lean_obj_tag(v___x_483_) == 0)
{
return v___x_480_;
}
else
{
lean_object* v_head_484_; lean_object* v___x_485_; uint8_t v___x_486_; 
v_head_484_ = lean_ctor_get(v___x_483_, 0);
lean_inc(v_head_484_);
v___x_485_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__1));
v___x_486_ = lean_string_dec_eq(v_head_484_, v___x_485_);
if (v___x_486_ == 0)
{
lean_object* v___x_487_; uint8_t v___x_488_; 
v___x_487_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validNamespace___closed__2));
v___x_488_ = lean_string_dec_eq(v_head_484_, v___x_487_);
lean_dec(v_head_484_);
if (v___x_488_ == 0)
{
uint8_t v___x_489_; 
v___x_489_ = lp_leanfran_x2dcpp_List_all___at___00LeanCpp_validNamespace_spec__0(v___x_483_);
return v___x_489_;
}
else
{
lean_dec_ref_known(v___x_483_, 2);
return v___x_480_;
}
}
else
{
lean_dec_ref_known(v___x_483_, 2);
lean_dec(v_head_484_);
return v___x_480_;
}
}
}
else
{
uint8_t v___x_490_; 
v___x_490_ = 0;
return v___x_490_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_validNamespace___boxed(lean_object* v_s_491_){
_start:
{
uint8_t v_res_492_; lean_object* v_r_493_; 
v_res_492_ = lp_leanfran_x2dcpp_LeanCpp_validNamespace(v_s_491_);
lean_dec_ref(v_s_491_);
v_r_493_ = lean_box(v_res_492_);
return v_r_493_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00LeanCpp_validHeaderPath_spec__1(lean_object* v_x_495_){
_start:
{
if (lean_obj_tag(v_x_495_) == 0)
{
uint8_t v___x_496_; 
v___x_496_ = 0;
return v___x_496_;
}
else
{
lean_object* v_head_497_; lean_object* v_tail_498_; lean_object* v___x_499_; lean_object* v___x_500_; uint8_t v___x_501_; 
v_head_497_ = lean_ctor_get(v_x_495_, 0);
v_tail_498_ = lean_ctor_get(v_x_495_, 1);
v___x_499_ = lean_string_utf8_byte_size(v_head_497_);
v___x_500_ = lean_unsigned_to_nat(0u);
v___x_501_ = lean_nat_dec_eq(v___x_499_, v___x_500_);
if (v___x_501_ == 0)
{
lean_object* v___x_502_; uint8_t v___x_503_; 
v___x_502_ = ((lean_object*)(lp_leanfran_x2dcpp_List_any___at___00LeanCpp_validHeaderPath_spec__1___closed__0));
v___x_503_ = lean_string_dec_eq(v_head_497_, v___x_502_);
if (v___x_503_ == 0)
{
v_x_495_ = v_tail_498_;
goto _start;
}
else
{
return v___x_503_;
}
}
else
{
return v___x_501_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00LeanCpp_validHeaderPath_spec__1___boxed(lean_object* v_x_505_){
_start:
{
uint8_t v_res_506_; lean_object* v_r_507_; 
v_res_506_ = lp_leanfran_x2dcpp_List_any___at___00LeanCpp_validHeaderPath_spec__1(v_x_505_);
lean_dec(v_x_505_);
v_r_507_ = lean_box(v_res_506_);
return v_r_507_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0___redArg(lean_object* v_s_508_, lean_object* v_a_509_, uint8_t v_b_510_){
_start:
{
lean_object* v_str_511_; lean_object* v_startInclusive_512_; lean_object* v_endExclusive_513_; lean_object* v___x_514_; uint8_t v_decide_515_; 
v_str_511_ = lean_ctor_get(v_s_508_, 0);
v_startInclusive_512_ = lean_ctor_get(v_s_508_, 1);
v_endExclusive_513_ = lean_ctor_get(v_s_508_, 2);
v___x_514_ = lean_nat_sub(v_endExclusive_513_, v_startInclusive_512_);
v_decide_515_ = lean_nat_dec_eq(v_a_509_, v___x_514_);
lean_dec(v___x_514_);
if (v_decide_515_ == 0)
{
lean_object* v___x_516_; uint8_t v___y_518_; uint32_t v___x_522_; uint32_t v___x_523_; uint8_t v___x_524_; 
v___x_516_ = lean_nat_add(v_startInclusive_512_, v_a_509_);
lean_dec(v_a_509_);
v___x_522_ = lean_string_utf8_get_fast(v_str_511_, v___x_516_);
v___x_523_ = 34;
v___x_524_ = lean_uint32_dec_eq(v___x_522_, v___x_523_);
if (v___x_524_ == 0)
{
uint32_t v___x_525_; uint8_t v___x_526_; 
v___x_525_ = 92;
v___x_526_ = lean_uint32_dec_eq(v___x_522_, v___x_525_);
if (v___x_526_ == 0)
{
uint32_t v___x_527_; uint8_t v___x_528_; 
v___x_527_ = 10;
v___x_528_ = lean_uint32_dec_eq(v___x_522_, v___x_527_);
if (v___x_528_ == 0)
{
uint32_t v___x_529_; uint8_t v___x_530_; 
v___x_529_ = 13;
v___x_530_ = lean_uint32_dec_eq(v___x_522_, v___x_529_);
if (v___x_530_ == 0)
{
uint32_t v___x_531_; uint8_t v___x_532_; 
v___x_531_ = 0;
v___x_532_ = lean_uint32_dec_eq(v___x_522_, v___x_531_);
if (v___x_532_ == 0)
{
uint32_t v___x_533_; uint8_t v___x_534_; 
v___x_533_ = 60;
v___x_534_ = lean_uint32_dec_eq(v___x_522_, v___x_533_);
if (v___x_534_ == 0)
{
uint32_t v___x_535_; uint8_t v___x_536_; 
v___x_535_ = 62;
v___x_536_ = lean_uint32_dec_eq(v___x_522_, v___x_535_);
v___y_518_ = v___x_536_;
goto v___jp_517_;
}
else
{
v___y_518_ = v___x_534_;
goto v___jp_517_;
}
}
else
{
v___y_518_ = v___x_532_;
goto v___jp_517_;
}
}
else
{
v___y_518_ = v___x_530_;
goto v___jp_517_;
}
}
else
{
v___y_518_ = v___x_528_;
goto v___jp_517_;
}
}
else
{
v___y_518_ = v___x_526_;
goto v___jp_517_;
}
}
else
{
v___y_518_ = v___x_524_;
goto v___jp_517_;
}
v___jp_517_:
{
if (v___y_518_ == 0)
{
lean_object* v___x_519_; lean_object* v___x_520_; 
v___x_519_ = lean_string_utf8_next_fast(v_str_511_, v___x_516_);
lean_dec(v___x_516_);
v___x_520_ = lean_nat_sub(v___x_519_, v_startInclusive_512_);
v_a_509_ = v___x_520_;
v_b_510_ = v_decide_515_;
goto _start;
}
else
{
lean_dec(v___x_516_);
return v___y_518_;
}
}
}
else
{
lean_dec(v_a_509_);
return v_b_510_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0___redArg___boxed(lean_object* v_s_537_, lean_object* v_a_538_, lean_object* v_b_539_){
_start:
{
uint8_t v_b_boxed_540_; uint8_t v_res_541_; lean_object* v_r_542_; 
v_b_boxed_540_ = lean_unbox(v_b_539_);
v_res_541_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0___redArg(v_s_537_, v_a_538_, v_b_boxed_540_);
lean_dec_ref(v_s_537_);
v_r_542_ = lean_box(v_res_541_);
return v_r_542_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0(lean_object* v_s_543_){
_start:
{
lean_object* v_searcher_544_; uint8_t v___x_545_; uint8_t v___x_546_; 
v_searcher_544_ = lean_unsigned_to_nat(0u);
v___x_545_ = 0;
v___x_546_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0___redArg(v_s_543_, v_searcher_544_, v___x_545_);
return v___x_546_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0___boxed(lean_object* v_s_547_){
_start:
{
uint8_t v_res_548_; lean_object* v_r_549_; 
v_res_548_ = lp_leanfran_x2dcpp_String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0(v_s_547_);
lean_dec_ref(v_s_547_);
v_r_549_ = lean_box(v_res_548_);
return v_r_549_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__1(void){
_start:
{
lean_object* v___x_551_; lean_object* v___x_552_; 
v___x_551_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__0));
v___x_552_ = lean_string_utf8_byte_size(v___x_551_);
return v___x_552_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__3(void){
_start:
{
lean_object* v___x_554_; lean_object* v___x_555_; 
v___x_554_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__2));
v___x_555_ = lean_string_utf8_byte_size(v___x_554_);
return v___x_555_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__5(void){
_start:
{
lean_object* v___x_557_; lean_object* v___x_558_; 
v___x_557_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__4));
v___x_558_ = lean_string_utf8_byte_size(v___x_557_);
return v___x_558_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__8(void){
_start:
{
lean_object* v___x_561_; lean_object* v___x_562_; 
v___x_561_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__7));
v___x_562_ = lean_string_utf8_byte_size(v___x_561_);
return v___x_562_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_validHeaderPath(lean_object* v_s_563_){
_start:
{
lean_object* v___x_588_; lean_object* v___x_589_; uint8_t v___x_590_; 
v___x_588_ = lean_string_utf8_byte_size(v_s_563_);
v___x_589_ = lean_unsigned_to_nat(0u);
v___x_590_ = lean_nat_dec_eq(v___x_588_, v___x_589_);
if (v___x_590_ == 0)
{
uint8_t v___x_591_; 
lean_inc_ref(v_s_563_);
v___x_591_ = l_System_FilePath_isAbsolute(v_s_563_);
if (v___x_591_ == 0)
{
lean_object* v___x_592_; uint8_t v___x_593_; 
lean_inc_ref(v_s_563_);
v___x_592_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_592_, 0, v_s_563_);
lean_ctor_set(v___x_592_, 1, v___x_589_);
lean_ctor_set(v___x_592_, 2, v___x_588_);
v___x_593_ = lp_leanfran_x2dcpp_String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0(v___x_592_);
lean_dec_ref_known(v___x_592_, 3);
if (v___x_593_ == 0)
{
lean_object* v___x_594_; lean_object* v___x_595_; lean_object* v___x_596_; uint8_t v___x_597_; 
v___x_594_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__6));
v___x_595_ = lean_box(0);
v___x_596_ = l_String_splitOnAux(v_s_563_, v___x_594_, v___x_589_, v___x_589_, v___x_589_, v___x_595_);
v___x_597_ = lp_leanfran_x2dcpp_List_any___at___00LeanCpp_validHeaderPath_spec__1(v___x_596_);
lean_dec(v___x_596_);
if (v___x_597_ == 0)
{
lean_object* v___x_598_; lean_object* v___x_599_; uint8_t v___x_600_; 
v___x_598_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__7));
v___x_599_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__8, &lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__8_once, _init_lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__8);
v___x_600_ = lean_nat_dec_le(v___x_599_, v___x_588_);
if (v___x_600_ == 0)
{
goto v___jp_580_;
}
else
{
lean_object* v___x_601_; uint8_t v___x_602_; 
v___x_601_ = lean_nat_sub(v___x_588_, v___x_599_);
v___x_602_ = lean_string_memcmp(v_s_563_, v___x_598_, v___x_601_, v___x_589_, v___x_599_);
lean_dec(v___x_601_);
if (v___x_602_ == 0)
{
goto v___jp_580_;
}
else
{
lean_dec_ref(v_s_563_);
return v___x_602_;
}
}
}
else
{
lean_dec_ref(v_s_563_);
return v___x_593_;
}
}
else
{
lean_dec_ref(v_s_563_);
return v___x_591_;
}
}
else
{
lean_dec_ref(v_s_563_);
return v___x_590_;
}
}
else
{
uint8_t v___x_603_; 
lean_dec_ref(v_s_563_);
v___x_603_ = 0;
return v___x_603_;
}
v___jp_564_:
{
lean_object* v___x_565_; lean_object* v___x_566_; lean_object* v___x_567_; uint8_t v___x_568_; 
v___x_565_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__0));
v___x_566_ = lean_string_utf8_byte_size(v_s_563_);
v___x_567_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__1, &lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__1_once, _init_lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__1);
v___x_568_ = lean_nat_dec_le(v___x_567_, v___x_566_);
if (v___x_568_ == 0)
{
lean_dec_ref(v_s_563_);
return v___x_568_;
}
else
{
lean_object* v___x_569_; lean_object* v___x_570_; uint8_t v___x_571_; 
v___x_569_ = lean_unsigned_to_nat(0u);
v___x_570_ = lean_nat_sub(v___x_566_, v___x_567_);
v___x_571_ = lean_string_memcmp(v_s_563_, v___x_565_, v___x_570_, v___x_569_, v___x_567_);
lean_dec(v___x_570_);
lean_dec_ref(v_s_563_);
return v___x_571_;
}
}
v___jp_572_:
{
lean_object* v___x_573_; lean_object* v___x_574_; lean_object* v___x_575_; uint8_t v___x_576_; 
v___x_573_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__2));
v___x_574_ = lean_string_utf8_byte_size(v_s_563_);
v___x_575_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__3, &lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__3_once, _init_lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__3);
v___x_576_ = lean_nat_dec_le(v___x_575_, v___x_574_);
if (v___x_576_ == 0)
{
goto v___jp_564_;
}
else
{
lean_object* v___x_577_; lean_object* v___x_578_; uint8_t v___x_579_; 
v___x_577_ = lean_unsigned_to_nat(0u);
v___x_578_ = lean_nat_sub(v___x_574_, v___x_575_);
v___x_579_ = lean_string_memcmp(v_s_563_, v___x_573_, v___x_578_, v___x_577_, v___x_575_);
lean_dec(v___x_578_);
if (v___x_579_ == 0)
{
goto v___jp_564_;
}
else
{
lean_dec_ref(v_s_563_);
return v___x_579_;
}
}
}
v___jp_580_:
{
lean_object* v___x_581_; lean_object* v___x_582_; lean_object* v___x_583_; uint8_t v___x_584_; 
v___x_581_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__4));
v___x_582_ = lean_string_utf8_byte_size(v_s_563_);
v___x_583_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__5, &lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__5_once, _init_lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___closed__5);
v___x_584_ = lean_nat_dec_le(v___x_583_, v___x_582_);
if (v___x_584_ == 0)
{
goto v___jp_572_;
}
else
{
lean_object* v___x_585_; lean_object* v___x_586_; uint8_t v___x_587_; 
v___x_585_ = lean_unsigned_to_nat(0u);
v___x_586_ = lean_nat_sub(v___x_582_, v___x_583_);
v___x_587_ = lean_string_memcmp(v_s_563_, v___x_581_, v___x_586_, v___x_585_, v___x_583_);
lean_dec(v___x_586_);
if (v___x_587_ == 0)
{
goto v___jp_572_;
}
else
{
lean_dec_ref(v_s_563_);
return v___x_587_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_validHeaderPath___boxed(lean_object* v_s_604_){
_start:
{
uint8_t v_res_605_; lean_object* v_r_606_; 
v_res_605_ = lp_leanfran_x2dcpp_LeanCpp_validHeaderPath(v_s_604_);
v_r_606_ = lean_box(v_res_605_);
return v_r_606_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0(lean_object* v_s_607_, lean_object* v_inst_608_, lean_object* v_R_609_, lean_object* v_a_610_, uint8_t v_b_611_, lean_object* v_c_612_){
_start:
{
uint8_t v___x_613_; 
v___x_613_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0___redArg(v_s_607_, v_a_610_, v_b_611_);
return v___x_613_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0___boxed(lean_object* v_s_614_, lean_object* v_inst_615_, lean_object* v_R_616_, lean_object* v_a_617_, lean_object* v_b_618_, lean_object* v_c_619_){
_start:
{
uint8_t v_b_boxed_620_; uint8_t v_res_621_; lean_object* v_r_622_; 
v_b_boxed_620_ = lean_unbox(v_b_618_);
v_res_621_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00LeanCpp_validHeaderPath_spec__0_spec__0(v_s_614_, v_inst_615_, v_R_616_, v_a_617_, v_b_boxed_620_, v_c_619_);
lean_dec_ref(v_s_614_);
v_r_622_ = lean_box(v_res_621_);
return v_r_622_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_validBinding(lean_object* v_s_624_){
_start:
{
lean_object* v___x_625_; uint8_t v___x_626_; lean_object* v___x_627_; lean_object* v___x_628_; lean_object* v___x_629_; 
v___x_625_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_validBinding___closed__0));
v___x_626_ = 0;
v___x_627_ = lean_unsigned_to_nat(0u);
v___x_628_ = lean_box(0);
v___x_629_ = l_String_splitOnAux(v_s_624_, v___x_625_, v___x_627_, v___x_627_, v___x_627_, v___x_628_);
if (lean_obj_tag(v___x_629_) == 1)
{
lean_object* v_tail_630_; 
v_tail_630_ = lean_ctor_get(v___x_629_, 1);
lean_inc(v_tail_630_);
if (lean_obj_tag(v_tail_630_) == 1)
{
lean_object* v_tail_631_; 
v_tail_631_ = lean_ctor_get(v_tail_630_, 1);
if (lean_obj_tag(v_tail_631_) == 0)
{
lean_object* v_head_632_; lean_object* v_head_633_; uint8_t v___x_634_; 
v_head_632_ = lean_ctor_get(v___x_629_, 0);
lean_inc(v_head_632_);
lean_dec_ref_known(v___x_629_, 2);
v_head_633_ = lean_ctor_get(v_tail_630_, 0);
lean_inc(v_head_633_);
lean_dec_ref_known(v_tail_630_, 2);
v___x_634_ = lp_leanfran_x2dcpp_LeanCpp_validHeaderPath(v_head_632_);
if (v___x_634_ == 0)
{
lean_dec(v_head_633_);
return v___x_634_;
}
else
{
uint8_t v___x_635_; 
v___x_635_ = lp_leanfran_x2dcpp_LeanCpp_validNamespace(v_head_633_);
lean_dec(v_head_633_);
return v___x_635_;
}
}
else
{
lean_dec_ref_known(v_tail_630_, 2);
lean_dec_ref_known(v___x_629_, 2);
return v___x_626_;
}
}
else
{
lean_dec_ref_known(v___x_629_, 2);
lean_dec(v_tail_630_);
return v___x_626_;
}
}
else
{
lean_dec(v___x_629_);
return v___x_626_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_validBinding___boxed(lean_object* v_s_636_){
_start:
{
uint8_t v_res_637_; lean_object* v_r_638_; 
v_res_637_ = lp_leanfran_x2dcpp_LeanCpp_validBinding(v_s_636_);
lean_dec_ref(v_s_636_);
v_r_638_ = lean_box(v_res_637_);
return v_r_638_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_outputName(lean_object* v_module_640_){
_start:
{
lean_object* v___x_641_; lean_object* v_base_642_; uint8_t v___x_643_; 
v___x_641_ = lp_leanfran_x2dcpp_Leanfran_componentString(v_module_640_);
v_base_642_ = lp_leanfran_x2dcpp_Leanfran_snakeCase(v___x_641_);
lean_inc_ref(v_base_642_);
v___x_643_ = lp_leanfran_x2dcpp_LeanCpp_validIdentifier(v_base_642_);
if (v___x_643_ == 0)
{
lean_object* v___x_644_; lean_object* v___x_645_; 
v___x_644_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_outputName___closed__0));
v___x_645_ = lean_string_append(v___x_644_, v_base_642_);
lean_dec_ref(v_base_642_);
return v___x_645_;
}
else
{
return v_base_642_;
}
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_generate___redArg___closed__1(void){
_start:
{
lean_object* v___x_657_; lean_object* v___x_658_; 
v___x_657_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_generate___redArg___closed__0));
v___x_658_ = l_Lean_stringToMessageData(v___x_657_);
return v___x_658_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_generate___redArg(lean_object* v_a_659_, lean_object* v_a_660_){
_start:
{
lean_object* v___x_662_; lean_object* v___x_663_; 
v___x_662_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_generate___redArg___closed__1, &lp_leanfran_x2dcpp_LeanCpp_generate___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_LeanCpp_generate___redArg___closed__1);
v___x_663_ = l_Lean_throwError___at___00Lean_PostprocessTraces_findStoredTrace_spec__0___redArg(v___x_662_, v_a_659_, v_a_660_);
return v___x_663_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_generate___redArg___boxed(lean_object* v_a_664_, lean_object* v_a_665_, lean_object* v_a_666_){
_start:
{
lean_object* v_res_667_; 
v_res_667_ = lp_leanfran_x2dcpp_LeanCpp_generate___redArg(v_a_664_, v_a_665_);
lean_dec(v_a_665_);
lean_dec_ref(v_a_664_);
return v_res_667_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_generate(lean_object* v___job_668_, lean_object* v_a_669_, lean_object* v_a_670_){
_start:
{
lean_object* v___x_672_; 
v___x_672_ = lp_leanfran_x2dcpp_LeanCpp_generate___redArg(v_a_669_, v_a_670_);
return v___x_672_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_generate___boxed(lean_object* v___job_673_, lean_object* v_a_674_, lean_object* v_a_675_, lean_object* v_a_676_){
_start:
{
lean_object* v_res_677_; 
v_res_677_ = lp_leanfran_x2dcpp_LeanCpp_generate(v___job_673_, v_a_674_, v_a_675_);
lean_dec(v_a_675_);
lean_dec_ref(v_a_674_);
lean_dec_ref(v___job_673_);
return v_res_677_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Module(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Names(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_LeanCpp_Generate(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Module(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Names(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
