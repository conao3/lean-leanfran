// Lean compiler output
// Module: LeanCpp.Embed
// Imports: public import Init public meta import Init public import Leanfran.Embed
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
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
extern lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_cppLibSource___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 209, .m_capacity = 209, .m_length = 206, .m_data = "namespace Cpp\n\ninductive Exc where\n  | signedOverflow\n  | divisionByZero\n  | invalidShift\n  | missingReturn\n  | fuelExhausted\n  deriving BEq, DecidableEq, Repr\n\nabbrev M (α : Type) := Except Exc α\n\nend Cpp\n"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_cppLibSource___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_cppLibSource___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_cppLibSource = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_cppLibSource___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_lakefile___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 386, .m_capacity = 386, .m_length = 385, .m_data = "name = \"leanfran_project\"\ndefaultTargets = [\"LeanCppEmbed\", \"LeanCppCsimp\"]\n\n[[lean_lib]]\nname = \"LeanCppEmbed\"\nglobs = [\"LeanCppEmbed.+\"]\n\n[[lean_lib]]\nname = \"LeanCppCsimp\"\n\n[[lean_lib]]\nname = \"LeanCppModels\"\n\n[[lean_lib]]\nname = \"LeanCppLib\"\nglobs = [\"LeanCppLib.+\"]\n\n[[lean_lib]]\nname = \"LeanCppModel\"\nglobs = [\"LeanCppModel.+\"]\n\n[[lean_lib]]\nname = \"Proofs\"\nglobs = [\"Proofs.+\"]\n"};
static const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_lakefile___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_lakefile___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_lakefile = (const lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_lakefile___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 38, .m_capacity = 38, .m_length = 37, .m_data = "C++ embed scan is not yet implemented"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__1_value;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__3;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 43, .m_capacity = 43, .m_length = 42, .m_data = "C++ embed translate is not yet implemented"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__2;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__3(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__3___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__4___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 42, .m_capacity = 42, .m_length = 41, .m_data = "C++ embed generate is not yet implemented"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__2;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__0___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__1_value;
static const lean_closure_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___boxed, .m_arity = 4, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__2_value;
static const lean_closure_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__3___boxed, .m_arity = 3, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__3_value;
static const lean_closure_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__4___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__4_value;
static const lean_closure_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___boxed, .m_arity = 5, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__5_value;
static const lean_closure_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___boxed, .m_arity = 5, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "cpp"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "CMakeLists.txt"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__8_value;
static const lean_ctor_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__8_value)}};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "LeanCppLib/Cpp.lean"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__10_value;
static const lean_ctor_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*3 + 0, .m_other = 3, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__10_value),((lean_object*)&lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_cppLibSource___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__11_value;
static const lean_array_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__11_value)}};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "LeanCppCsimp"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__13_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "LeanCppEmbed"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__14_value;
static const lean_array_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__14_value)}};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__15_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "/cpp/"};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__16_value;
static const lean_array_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__16_value)}};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__17 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__17_value;
static const lean_string_object lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__18 = (const lean_object*)&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__18_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__0(lean_object* v_x_7_){
_start:
{
lean_object* v___x_9_; lean_object* v___x_10_; 
v___x_9_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__0___closed__0));
v___x_10_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_10_, 0, v___x_9_);
return v___x_10_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__0___boxed(lean_object* v_x_11_, lean_object* v___y_12_){
_start:
{
lean_object* v_res_13_; 
v_res_13_ = lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__0(v_x_11_);
lean_dec_ref(v_x_11_);
return v_res_13_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__2(void){
_start:
{
lean_object* v___x_16_; lean_object* v___x_17_; lean_object* v___x_18_; 
v___x_16_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__1));
v___x_17_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__0));
v___x_18_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_17_, v___x_16_);
return v___x_18_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__3(void){
_start:
{
lean_object* v___x_19_; lean_object* v___x_20_; 
v___x_19_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__2, &lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__2_once, _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__2);
v___x_20_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_20_, 0, v___x_19_);
return v___x_20_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1(lean_object* v_x_21_){
_start:
{
lean_object* v___x_23_; lean_object* v___x_24_; 
v___x_23_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__3, &lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__3_once, _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__3);
v___x_24_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_24_, 0, v___x_23_);
return v___x_24_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___boxed(lean_object* v_x_25_, lean_object* v___y_26_){
_start:
{
lean_object* v_res_27_; 
v_res_27_ = lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1(v_x_25_);
lean_dec_ref(v_x_25_);
return v_res_27_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__1(void){
_start:
{
lean_object* v___x_29_; lean_object* v___x_30_; lean_object* v___x_31_; 
v___x_29_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__1));
v___x_30_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__0));
v___x_31_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_30_, v___x_29_);
return v___x_31_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__2(void){
_start:
{
lean_object* v___x_32_; lean_object* v___x_33_; 
v___x_32_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__1, &lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__1_once, _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__1);
v___x_33_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_33_, 0, v___x_32_);
return v___x_33_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2(lean_object* v_x_34_, lean_object* v_x_35_, lean_object* v_x_36_){
_start:
{
lean_object* v___x_38_; lean_object* v___x_39_; 
v___x_38_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__2, &lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__2_once, _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___closed__2);
v___x_39_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_39_, 0, v___x_38_);
return v___x_39_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2___boxed(lean_object* v_x_40_, lean_object* v_x_41_, lean_object* v_x_42_, lean_object* v___y_43_){
_start:
{
lean_object* v_res_44_; 
v_res_44_ = lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__2(v_x_40_, v_x_41_, v_x_42_);
lean_dec_ref(v_x_42_);
lean_dec_ref(v_x_40_);
return v_res_44_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__3(lean_object* v_x_45_, lean_object* v_x_46_, lean_object* v_x_47_){
_start:
{
uint8_t v___x_48_; 
v___x_48_ = 1;
return v___x_48_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__3___boxed(lean_object* v_x_49_, lean_object* v_x_50_, lean_object* v_x_51_){
_start:
{
uint8_t v_res_52_; lean_object* v_r_53_; 
v_res_52_ = lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__3(v_x_49_, v_x_50_, v_x_51_);
lean_dec_ref(v_x_51_);
lean_dec_ref(v_x_50_);
lean_dec_ref(v_x_49_);
v_r_53_ = lean_box(v_res_52_);
return v_r_53_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__4(lean_object* v_x_54_, lean_object* v_x_55_){
_start:
{
uint8_t v___x_56_; 
v___x_56_ = 0;
return v___x_56_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__4___boxed(lean_object* v_x_57_, lean_object* v_x_58_){
_start:
{
uint8_t v_res_59_; lean_object* v_r_60_; 
v_res_59_ = lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__4(v_x_57_, v_x_58_);
lean_dec_ref(v_x_58_);
lean_dec_ref(v_x_57_);
v_r_60_ = lean_box(v_res_59_);
return v_r_60_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__1(void){
_start:
{
lean_object* v___x_62_; lean_object* v___x_63_; lean_object* v___x_64_; 
v___x_62_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__1___closed__1));
v___x_63_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__0));
v___x_64_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_63_, v___x_62_);
return v___x_64_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__2(void){
_start:
{
lean_object* v___x_65_; lean_object* v___x_66_; 
v___x_65_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__1, &lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__1_once, _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__1);
v___x_66_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_66_, 0, v___x_65_);
return v___x_66_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5(lean_object* v_x_67_, lean_object* v_x_68_, lean_object* v_x_69_, lean_object* v_x_70_){
_start:
{
lean_object* v___x_72_; lean_object* v___x_73_; 
v___x_72_ = lean_obj_once(&lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__2, &lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__2_once, _init_lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___closed__2);
v___x_73_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_73_, 0, v___x_72_);
return v___x_73_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5___boxed(lean_object* v_x_74_, lean_object* v_x_75_, lean_object* v_x_76_, lean_object* v_x_77_, lean_object* v___y_78_){
_start:
{
lean_object* v_res_79_; 
v_res_79_ = lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__5(v_x_74_, v_x_75_, v_x_76_, v_x_77_);
lean_dec_ref(v_x_77_);
lean_dec_ref(v_x_76_);
lean_dec_ref(v_x_74_);
return v_res_79_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6(lean_object* v_x_84_, lean_object* v_x_85_, lean_object* v_x_86_, lean_object* v_x_87_){
_start:
{
lean_object* v___x_89_; lean_object* v___x_90_; 
v___x_89_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___closed__1));
v___x_90_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_90_, 0, v___x_89_);
return v___x_90_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6___boxed(lean_object* v_x_91_, lean_object* v_x_92_, lean_object* v_x_93_, lean_object* v_x_94_, lean_object* v___y_95_){
_start:
{
lean_object* v_res_96_; 
v_res_96_ = lp_leanfran_x2dcpp_LeanCpp_Embed_backend___lam__6(v_x_91_, v_x_92_, v_x_93_, v_x_94_);
lean_dec_ref(v_x_94_);
lean_dec_ref(v_x_93_);
lean_dec_ref(v_x_91_);
return v_res_96_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_LeanCpp_Embed_backend(lean_object* v_generatorVersion_129_){
_start:
{
lean_object* v___f_130_; lean_object* v___f_131_; lean_object* v___f_132_; lean_object* v___f_133_; lean_object* v___f_134_; lean_object* v___f_135_; lean_object* v___f_136_; lean_object* v___x_137_; lean_object* v___x_138_; lean_object* v___x_139_; lean_object* v___x_140_; lean_object* v___x_141_; lean_object* v___x_142_; lean_object* v___x_143_; lean_object* v___x_144_; lean_object* v___x_145_; uint8_t v___x_146_; lean_object* v___x_147_; 
v___f_130_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__0));
v___f_131_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__1));
v___f_132_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__2));
v___f_133_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__3));
v___f_134_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__4));
v___f_135_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__5));
v___f_136_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__6));
v___x_137_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__7));
v___x_138_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__9));
v___x_139_ = lp_leanfran_x2dcpp_Leanfran_Config_languages;
v___x_140_ = ((lean_object*)(lp_leanfran_x2dcpp___private_LeanCpp_Embed_0__LeanCpp_Embed_lakefile___closed__0));
v___x_141_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__12));
v___x_142_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__13));
v___x_143_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__15));
v___x_144_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__17));
v___x_145_ = ((lean_object*)(lp_leanfran_x2dcpp_LeanCpp_Embed_backend___closed__18));
v___x_146_ = 2;
v___x_147_ = lean_alloc_ctor(0, 17, 1);
lean_ctor_set(v___x_147_, 0, v___x_137_);
lean_ctor_set(v___x_147_, 1, v_generatorVersion_129_);
lean_ctor_set(v___x_147_, 2, v___x_138_);
lean_ctor_set(v___x_147_, 3, v___x_139_);
lean_ctor_set(v___x_147_, 4, v___f_130_);
lean_ctor_set(v___x_147_, 5, v___f_131_);
lean_ctor_set(v___x_147_, 6, v___f_132_);
lean_ctor_set(v___x_147_, 7, v___f_133_);
lean_ctor_set(v___x_147_, 8, v___x_140_);
lean_ctor_set(v___x_147_, 9, v___x_141_);
lean_ctor_set(v___x_147_, 10, v___x_142_);
lean_ctor_set(v___x_147_, 11, v___x_143_);
lean_ctor_set(v___x_147_, 12, v___x_144_);
lean_ctor_set(v___x_147_, 13, v___x_145_);
lean_ctor_set(v___x_147_, 14, v___f_134_);
lean_ctor_set(v___x_147_, 15, v___f_135_);
lean_ctor_set(v___x_147_, 16, v___f_136_);
lean_ctor_set_uint8(v___x_147_, sizeof(void*)*17, v___x_146_);
return v___x_147_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_LeanCpp_Embed(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
