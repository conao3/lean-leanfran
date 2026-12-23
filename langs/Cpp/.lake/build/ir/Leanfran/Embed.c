// Lean compiler output
// Module: Leanfran.Embed
// Imports: public import Init public meta import Init public import Leanfran.Embed.Types public import Leanfran.Embed.Backend public import Leanfran.Embed.Host public import Leanfran.Embed.Batch public import Leanfran.Embed.Project public import Leanfran.Embed.Support public import Leanfran.Embed.Workspace public import Leanfran.Embed.Models public import Leanfran.Embed.Diagnostics public import Leanfran.Embed.Manifest public import Leanfran.Embed.Lock public import Leanfran.Embed.Csimp public import Leanfran.Embed.Install public import Leanfran.Embed.Sync public import Leanfran.Embed.Verify public import Leanfran.Embed.Theorems public import Leanfran.Embed.Cli public import Leanfran.Embed.All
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
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Types(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Backend(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Host(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Batch(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Project(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Support(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Workspace(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Models(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Diagnostics(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Manifest(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Lock(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Csimp(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Install(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Sync(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Verify(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Theorems(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Cli(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_All(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Backend(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Host(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Batch(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Project(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Support(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Workspace(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Models(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Diagnostics(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Manifest(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Lock(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Csimp(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Install(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Sync(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Verify(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Theorems(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Cli(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_All(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
