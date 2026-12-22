// Lean compiler output
// Module: Lasm.Target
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
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* l_Repr_addAppParen(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_nat_to_int(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_ctorIdx(uint8_t);
LEAN_EXPORT lean_object* l_Lasm_Target_ctorIdx___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_ctorElim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_ctorElim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_ctorElim(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_node_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_node_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_node_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_node_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_lambda_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_lambda_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_lambda_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_lambda_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_lambdaEdge_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_lambdaEdge_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_lambdaEdge_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_lambdaEdge_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_vercel_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_vercel_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_vercel_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_vercel_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_netlify_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_netlify_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_netlify_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_netlify_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_azureFunctions_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_azureFunctions_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_azureFunctions_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_azureFunctions_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_cloudFunctions_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_cloudFunctions_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_cloudFunctions_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_cloudFunctions_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_workers_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_workers_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_workers_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_workers_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_vercelEdge_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_vercelEdge_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_vercelEdge_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_vercelEdge_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_netlifyEdge_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_netlifyEdge_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_netlifyEdge_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_netlifyEdge_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_bun_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_bun_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_bun_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_bun_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_deno_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_deno_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_deno_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_deno_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_denoDeploy_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_denoDeploy_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_denoDeploy_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_denoDeploy_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_supabaseEdge_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_supabaseEdge_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_supabaseEdge_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_supabaseEdge_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_wasi_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_wasi_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_wasi_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_wasi_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_fastly_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_fastly_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_fastly_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_fastly_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_wasiHttp_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_wasiHttp_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_wasiHttp_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_wasiHttp_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_ic_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_ic_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_ic_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_ic_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_browser_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_browser_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_browser_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_browser_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t l_Lasm_Target_ofNat(lean_object*);
LEAN_EXPORT lean_object* l_Lasm_Target_ofNat___boxed(lean_object*);
LEAN_EXPORT uint8_t l_Lasm_instDecidableEqTarget(uint8_t, uint8_t);
LEAN_EXPORT lean_object* l_Lasm_instDecidableEqTarget___boxed(lean_object*, lean_object*);
static const lean_string_object l_Lasm_instReprTarget_repr___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "Lasm.Target.node"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__0 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__0_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__0_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__1 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__1_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "Lasm.Target.lambda"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__2 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__2_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__2_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__3 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__3_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "Lasm.Target.lambdaEdge"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__4 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__4_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__4_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__5 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__5_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "Lasm.Target.vercel"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__6 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__6_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__6_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__7 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__7_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "Lasm.Target.netlify"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__8 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__8_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__8_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__9 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__9_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "Lasm.Target.azureFunctions"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__10 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__10_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__10_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__11 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__11_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "Lasm.Target.cloudFunctions"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__12 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__12_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__12_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__13 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__13_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "Lasm.Target.workers"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__14 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__14_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__14_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__15 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__15_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "Lasm.Target.vercelEdge"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__16 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__16_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__16_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__17 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__17_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "Lasm.Target.netlifyEdge"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__18 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__18_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__18_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__19 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__19_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__20_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = "Lasm.Target.bun"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__20 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__20_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__21_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__20_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__21 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__21_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__22_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "Lasm.Target.deno"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__22 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__22_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__23_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__22_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__23 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__23_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__24_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "Lasm.Target.denoDeploy"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__24 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__24_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__25_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__24_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__25 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__25_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__26_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 25, .m_capacity = 25, .m_length = 24, .m_data = "Lasm.Target.supabaseEdge"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__26 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__26_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__27_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__26_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__27 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__27_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__28_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "Lasm.Target.wasi"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__28 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__28_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__29_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__28_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__29 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__29_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__30_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "Lasm.Target.fastly"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__30 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__30_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__31_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__30_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__31 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__31_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__32_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "Lasm.Target.wasiHttp"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__32 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__32_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__33_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__32_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__33 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__33_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__34_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "Lasm.Target.ic"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__34 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__34_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__35_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__34_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__35 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__35_value;
static const lean_string_object l_Lasm_instReprTarget_repr___closed__36_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "Lasm.Target.browser"};
static const lean_object* l_Lasm_instReprTarget_repr___closed__36 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__36_value;
static const lean_ctor_object l_Lasm_instReprTarget_repr___closed__37_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&l_Lasm_instReprTarget_repr___closed__36_value)}};
static const lean_object* l_Lasm_instReprTarget_repr___closed__37 = (const lean_object*)&l_Lasm_instReprTarget_repr___closed__37_value;
static lean_once_cell_t l_Lasm_instReprTarget_repr___closed__38_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_Lasm_instReprTarget_repr___closed__38;
static lean_once_cell_t l_Lasm_instReprTarget_repr___closed__39_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_Lasm_instReprTarget_repr___closed__39;
LEAN_EXPORT lean_object* l_Lasm_instReprTarget_repr(uint8_t, lean_object*);
LEAN_EXPORT lean_object* l_Lasm_instReprTarget_repr___boxed(lean_object*, lean_object*);
static const lean_closure_object l_Lasm_instReprTarget___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lasm_instReprTarget_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* l_Lasm_instReprTarget___closed__0 = (const lean_object*)&l_Lasm_instReprTarget___closed__0_value;
LEAN_EXPORT const lean_object* l_Lasm_instReprTarget = (const lean_object*)&l_Lasm_instReprTarget___closed__0_value;
LEAN_EXPORT uint8_t l_Lasm_instInhabitedTarget_default;
LEAN_EXPORT uint8_t l_Lasm_instInhabitedTarget;
static const lean_string_object l_Lasm_Target_name___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "node"};
static const lean_object* l_Lasm_Target_name___closed__0 = (const lean_object*)&l_Lasm_Target_name___closed__0_value;
static const lean_string_object l_Lasm_Target_name___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "lambda"};
static const lean_object* l_Lasm_Target_name___closed__1 = (const lean_object*)&l_Lasm_Target_name___closed__1_value;
static const lean_string_object l_Lasm_Target_name___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "lambda-edge"};
static const lean_object* l_Lasm_Target_name___closed__2 = (const lean_object*)&l_Lasm_Target_name___closed__2_value;
static const lean_string_object l_Lasm_Target_name___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "vercel"};
static const lean_object* l_Lasm_Target_name___closed__3 = (const lean_object*)&l_Lasm_Target_name___closed__3_value;
static const lean_string_object l_Lasm_Target_name___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "netlify"};
static const lean_object* l_Lasm_Target_name___closed__4 = (const lean_object*)&l_Lasm_Target_name___closed__4_value;
static const lean_string_object l_Lasm_Target_name___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = "azure-functions"};
static const lean_object* l_Lasm_Target_name___closed__5 = (const lean_object*)&l_Lasm_Target_name___closed__5_value;
static const lean_string_object l_Lasm_Target_name___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = "cloud-functions"};
static const lean_object* l_Lasm_Target_name___closed__6 = (const lean_object*)&l_Lasm_Target_name___closed__6_value;
static const lean_string_object l_Lasm_Target_name___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "workers"};
static const lean_object* l_Lasm_Target_name___closed__7 = (const lean_object*)&l_Lasm_Target_name___closed__7_value;
static const lean_string_object l_Lasm_Target_name___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "vercel-edge"};
static const lean_object* l_Lasm_Target_name___closed__8 = (const lean_object*)&l_Lasm_Target_name___closed__8_value;
static const lean_string_object l_Lasm_Target_name___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "netlify-edge"};
static const lean_object* l_Lasm_Target_name___closed__9 = (const lean_object*)&l_Lasm_Target_name___closed__9_value;
static const lean_string_object l_Lasm_Target_name___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "bun"};
static const lean_object* l_Lasm_Target_name___closed__10 = (const lean_object*)&l_Lasm_Target_name___closed__10_value;
static const lean_string_object l_Lasm_Target_name___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "deno"};
static const lean_object* l_Lasm_Target_name___closed__11 = (const lean_object*)&l_Lasm_Target_name___closed__11_value;
static const lean_string_object l_Lasm_Target_name___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "deno-deploy"};
static const lean_object* l_Lasm_Target_name___closed__12 = (const lean_object*)&l_Lasm_Target_name___closed__12_value;
static const lean_string_object l_Lasm_Target_name___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "supabase-edge"};
static const lean_object* l_Lasm_Target_name___closed__13 = (const lean_object*)&l_Lasm_Target_name___closed__13_value;
static const lean_string_object l_Lasm_Target_name___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "wasi"};
static const lean_object* l_Lasm_Target_name___closed__14 = (const lean_object*)&l_Lasm_Target_name___closed__14_value;
static const lean_string_object l_Lasm_Target_name___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "fastly"};
static const lean_object* l_Lasm_Target_name___closed__15 = (const lean_object*)&l_Lasm_Target_name___closed__15_value;
static const lean_string_object l_Lasm_Target_name___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "wasi-http"};
static const lean_object* l_Lasm_Target_name___closed__16 = (const lean_object*)&l_Lasm_Target_name___closed__16_value;
static const lean_string_object l_Lasm_Target_name___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "ic"};
static const lean_object* l_Lasm_Target_name___closed__17 = (const lean_object*)&l_Lasm_Target_name___closed__17_value;
static const lean_string_object l_Lasm_Target_name___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "browser"};
static const lean_object* l_Lasm_Target_name___closed__18 = (const lean_object*)&l_Lasm_Target_name___closed__18_value;
LEAN_EXPORT lean_object* l_Lasm_Target_name(uint8_t);
LEAN_EXPORT lean_object* l_Lasm_Target_name___boxed(lean_object*);
static const lean_closure_object l_Lasm_instToStringTarget___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lasm_Target_name___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* l_Lasm_instToStringTarget___closed__0 = (const lean_object*)&l_Lasm_instToStringTarget___closed__0_value;
LEAN_EXPORT const lean_object* l_Lasm_instToStringTarget = (const lean_object*)&l_Lasm_instToStringTarget___closed__0_value;
uint8_t lasm_target(lean_object*);
LEAN_EXPORT lean_object* l___private_Lasm_Target_0__Lasm_stamped___boxed(lean_object*);
static lean_once_cell_t l_Lasm_target___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static uint8_t l_Lasm_target___closed__0;
LEAN_EXPORT uint8_t l_Lasm_target;
LEAN_EXPORT lean_object* l_Lasm_Target_ctorIdx(uint8_t v_x_1_){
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
case 2:
{
lean_object* v___x_4_; 
v___x_4_ = lean_unsigned_to_nat(2u);
return v___x_4_;
}
case 3:
{
lean_object* v___x_5_; 
v___x_5_ = lean_unsigned_to_nat(3u);
return v___x_5_;
}
case 4:
{
lean_object* v___x_6_; 
v___x_6_ = lean_unsigned_to_nat(4u);
return v___x_6_;
}
case 5:
{
lean_object* v___x_7_; 
v___x_7_ = lean_unsigned_to_nat(5u);
return v___x_7_;
}
case 6:
{
lean_object* v___x_8_; 
v___x_8_ = lean_unsigned_to_nat(6u);
return v___x_8_;
}
case 7:
{
lean_object* v___x_9_; 
v___x_9_ = lean_unsigned_to_nat(7u);
return v___x_9_;
}
case 8:
{
lean_object* v___x_10_; 
v___x_10_ = lean_unsigned_to_nat(8u);
return v___x_10_;
}
case 9:
{
lean_object* v___x_11_; 
v___x_11_ = lean_unsigned_to_nat(9u);
return v___x_11_;
}
case 10:
{
lean_object* v___x_12_; 
v___x_12_ = lean_unsigned_to_nat(10u);
return v___x_12_;
}
case 11:
{
lean_object* v___x_13_; 
v___x_13_ = lean_unsigned_to_nat(11u);
return v___x_13_;
}
case 12:
{
lean_object* v___x_14_; 
v___x_14_ = lean_unsigned_to_nat(12u);
return v___x_14_;
}
case 13:
{
lean_object* v___x_15_; 
v___x_15_ = lean_unsigned_to_nat(13u);
return v___x_15_;
}
case 14:
{
lean_object* v___x_16_; 
v___x_16_ = lean_unsigned_to_nat(14u);
return v___x_16_;
}
case 15:
{
lean_object* v___x_17_; 
v___x_17_ = lean_unsigned_to_nat(15u);
return v___x_17_;
}
case 16:
{
lean_object* v___x_18_; 
v___x_18_ = lean_unsigned_to_nat(16u);
return v___x_18_;
}
case 17:
{
lean_object* v___x_19_; 
v___x_19_ = lean_unsigned_to_nat(17u);
return v___x_19_;
}
default: 
{
lean_object* v___x_20_; 
v___x_20_ = lean_unsigned_to_nat(18u);
return v___x_20_;
}
}
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_ctorIdx___boxed(lean_object* v_x_21_){
_start:
{
uint8_t v_x_boxed_22_; lean_object* v_res_23_; 
v_x_boxed_22_ = lean_unbox(v_x_21_);
v_res_23_ = l_Lasm_Target_ctorIdx(v_x_boxed_22_);
return v_res_23_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_ctorElim___redArg(lean_object* v_k_24_){
_start:
{
lean_inc(v_k_24_);
return v_k_24_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_ctorElim___redArg___boxed(lean_object* v_k_25_){
_start:
{
lean_object* v_res_26_; 
v_res_26_ = l_Lasm_Target_ctorElim___redArg(v_k_25_);
lean_dec(v_k_25_);
return v_res_26_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_ctorElim(lean_object* v_motive_27_, lean_object* v_ctorIdx_28_, uint8_t v_t_29_, lean_object* v_h_30_, lean_object* v_k_31_){
_start:
{
lean_inc(v_k_31_);
return v_k_31_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_ctorElim___boxed(lean_object* v_motive_32_, lean_object* v_ctorIdx_33_, lean_object* v_t_34_, lean_object* v_h_35_, lean_object* v_k_36_){
_start:
{
uint8_t v_t_boxed_37_; lean_object* v_res_38_; 
v_t_boxed_37_ = lean_unbox(v_t_34_);
v_res_38_ = l_Lasm_Target_ctorElim(v_motive_32_, v_ctorIdx_33_, v_t_boxed_37_, v_h_35_, v_k_36_);
lean_dec(v_k_36_);
lean_dec(v_ctorIdx_33_);
return v_res_38_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_node_elim___redArg(lean_object* v_node_39_){
_start:
{
lean_inc(v_node_39_);
return v_node_39_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_node_elim___redArg___boxed(lean_object* v_node_40_){
_start:
{
lean_object* v_res_41_; 
v_res_41_ = l_Lasm_Target_node_elim___redArg(v_node_40_);
lean_dec(v_node_40_);
return v_res_41_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_node_elim(lean_object* v_motive_42_, uint8_t v_t_43_, lean_object* v_h_44_, lean_object* v_node_45_){
_start:
{
lean_inc(v_node_45_);
return v_node_45_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_node_elim___boxed(lean_object* v_motive_46_, lean_object* v_t_47_, lean_object* v_h_48_, lean_object* v_node_49_){
_start:
{
uint8_t v_t_boxed_50_; lean_object* v_res_51_; 
v_t_boxed_50_ = lean_unbox(v_t_47_);
v_res_51_ = l_Lasm_Target_node_elim(v_motive_46_, v_t_boxed_50_, v_h_48_, v_node_49_);
lean_dec(v_node_49_);
return v_res_51_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_lambda_elim___redArg(lean_object* v_lambda_52_){
_start:
{
lean_inc(v_lambda_52_);
return v_lambda_52_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_lambda_elim___redArg___boxed(lean_object* v_lambda_53_){
_start:
{
lean_object* v_res_54_; 
v_res_54_ = l_Lasm_Target_lambda_elim___redArg(v_lambda_53_);
lean_dec(v_lambda_53_);
return v_res_54_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_lambda_elim(lean_object* v_motive_55_, uint8_t v_t_56_, lean_object* v_h_57_, lean_object* v_lambda_58_){
_start:
{
lean_inc(v_lambda_58_);
return v_lambda_58_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_lambda_elim___boxed(lean_object* v_motive_59_, lean_object* v_t_60_, lean_object* v_h_61_, lean_object* v_lambda_62_){
_start:
{
uint8_t v_t_boxed_63_; lean_object* v_res_64_; 
v_t_boxed_63_ = lean_unbox(v_t_60_);
v_res_64_ = l_Lasm_Target_lambda_elim(v_motive_59_, v_t_boxed_63_, v_h_61_, v_lambda_62_);
lean_dec(v_lambda_62_);
return v_res_64_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_lambdaEdge_elim___redArg(lean_object* v_lambdaEdge_65_){
_start:
{
lean_inc(v_lambdaEdge_65_);
return v_lambdaEdge_65_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_lambdaEdge_elim___redArg___boxed(lean_object* v_lambdaEdge_66_){
_start:
{
lean_object* v_res_67_; 
v_res_67_ = l_Lasm_Target_lambdaEdge_elim___redArg(v_lambdaEdge_66_);
lean_dec(v_lambdaEdge_66_);
return v_res_67_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_lambdaEdge_elim(lean_object* v_motive_68_, uint8_t v_t_69_, lean_object* v_h_70_, lean_object* v_lambdaEdge_71_){
_start:
{
lean_inc(v_lambdaEdge_71_);
return v_lambdaEdge_71_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_lambdaEdge_elim___boxed(lean_object* v_motive_72_, lean_object* v_t_73_, lean_object* v_h_74_, lean_object* v_lambdaEdge_75_){
_start:
{
uint8_t v_t_boxed_76_; lean_object* v_res_77_; 
v_t_boxed_76_ = lean_unbox(v_t_73_);
v_res_77_ = l_Lasm_Target_lambdaEdge_elim(v_motive_72_, v_t_boxed_76_, v_h_74_, v_lambdaEdge_75_);
lean_dec(v_lambdaEdge_75_);
return v_res_77_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_vercel_elim___redArg(lean_object* v_vercel_78_){
_start:
{
lean_inc(v_vercel_78_);
return v_vercel_78_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_vercel_elim___redArg___boxed(lean_object* v_vercel_79_){
_start:
{
lean_object* v_res_80_; 
v_res_80_ = l_Lasm_Target_vercel_elim___redArg(v_vercel_79_);
lean_dec(v_vercel_79_);
return v_res_80_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_vercel_elim(lean_object* v_motive_81_, uint8_t v_t_82_, lean_object* v_h_83_, lean_object* v_vercel_84_){
_start:
{
lean_inc(v_vercel_84_);
return v_vercel_84_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_vercel_elim___boxed(lean_object* v_motive_85_, lean_object* v_t_86_, lean_object* v_h_87_, lean_object* v_vercel_88_){
_start:
{
uint8_t v_t_boxed_89_; lean_object* v_res_90_; 
v_t_boxed_89_ = lean_unbox(v_t_86_);
v_res_90_ = l_Lasm_Target_vercel_elim(v_motive_85_, v_t_boxed_89_, v_h_87_, v_vercel_88_);
lean_dec(v_vercel_88_);
return v_res_90_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_netlify_elim___redArg(lean_object* v_netlify_91_){
_start:
{
lean_inc(v_netlify_91_);
return v_netlify_91_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_netlify_elim___redArg___boxed(lean_object* v_netlify_92_){
_start:
{
lean_object* v_res_93_; 
v_res_93_ = l_Lasm_Target_netlify_elim___redArg(v_netlify_92_);
lean_dec(v_netlify_92_);
return v_res_93_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_netlify_elim(lean_object* v_motive_94_, uint8_t v_t_95_, lean_object* v_h_96_, lean_object* v_netlify_97_){
_start:
{
lean_inc(v_netlify_97_);
return v_netlify_97_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_netlify_elim___boxed(lean_object* v_motive_98_, lean_object* v_t_99_, lean_object* v_h_100_, lean_object* v_netlify_101_){
_start:
{
uint8_t v_t_boxed_102_; lean_object* v_res_103_; 
v_t_boxed_102_ = lean_unbox(v_t_99_);
v_res_103_ = l_Lasm_Target_netlify_elim(v_motive_98_, v_t_boxed_102_, v_h_100_, v_netlify_101_);
lean_dec(v_netlify_101_);
return v_res_103_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_azureFunctions_elim___redArg(lean_object* v_azureFunctions_104_){
_start:
{
lean_inc(v_azureFunctions_104_);
return v_azureFunctions_104_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_azureFunctions_elim___redArg___boxed(lean_object* v_azureFunctions_105_){
_start:
{
lean_object* v_res_106_; 
v_res_106_ = l_Lasm_Target_azureFunctions_elim___redArg(v_azureFunctions_105_);
lean_dec(v_azureFunctions_105_);
return v_res_106_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_azureFunctions_elim(lean_object* v_motive_107_, uint8_t v_t_108_, lean_object* v_h_109_, lean_object* v_azureFunctions_110_){
_start:
{
lean_inc(v_azureFunctions_110_);
return v_azureFunctions_110_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_azureFunctions_elim___boxed(lean_object* v_motive_111_, lean_object* v_t_112_, lean_object* v_h_113_, lean_object* v_azureFunctions_114_){
_start:
{
uint8_t v_t_boxed_115_; lean_object* v_res_116_; 
v_t_boxed_115_ = lean_unbox(v_t_112_);
v_res_116_ = l_Lasm_Target_azureFunctions_elim(v_motive_111_, v_t_boxed_115_, v_h_113_, v_azureFunctions_114_);
lean_dec(v_azureFunctions_114_);
return v_res_116_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_cloudFunctions_elim___redArg(lean_object* v_cloudFunctions_117_){
_start:
{
lean_inc(v_cloudFunctions_117_);
return v_cloudFunctions_117_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_cloudFunctions_elim___redArg___boxed(lean_object* v_cloudFunctions_118_){
_start:
{
lean_object* v_res_119_; 
v_res_119_ = l_Lasm_Target_cloudFunctions_elim___redArg(v_cloudFunctions_118_);
lean_dec(v_cloudFunctions_118_);
return v_res_119_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_cloudFunctions_elim(lean_object* v_motive_120_, uint8_t v_t_121_, lean_object* v_h_122_, lean_object* v_cloudFunctions_123_){
_start:
{
lean_inc(v_cloudFunctions_123_);
return v_cloudFunctions_123_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_cloudFunctions_elim___boxed(lean_object* v_motive_124_, lean_object* v_t_125_, lean_object* v_h_126_, lean_object* v_cloudFunctions_127_){
_start:
{
uint8_t v_t_boxed_128_; lean_object* v_res_129_; 
v_t_boxed_128_ = lean_unbox(v_t_125_);
v_res_129_ = l_Lasm_Target_cloudFunctions_elim(v_motive_124_, v_t_boxed_128_, v_h_126_, v_cloudFunctions_127_);
lean_dec(v_cloudFunctions_127_);
return v_res_129_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_workers_elim___redArg(lean_object* v_workers_130_){
_start:
{
lean_inc(v_workers_130_);
return v_workers_130_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_workers_elim___redArg___boxed(lean_object* v_workers_131_){
_start:
{
lean_object* v_res_132_; 
v_res_132_ = l_Lasm_Target_workers_elim___redArg(v_workers_131_);
lean_dec(v_workers_131_);
return v_res_132_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_workers_elim(lean_object* v_motive_133_, uint8_t v_t_134_, lean_object* v_h_135_, lean_object* v_workers_136_){
_start:
{
lean_inc(v_workers_136_);
return v_workers_136_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_workers_elim___boxed(lean_object* v_motive_137_, lean_object* v_t_138_, lean_object* v_h_139_, lean_object* v_workers_140_){
_start:
{
uint8_t v_t_boxed_141_; lean_object* v_res_142_; 
v_t_boxed_141_ = lean_unbox(v_t_138_);
v_res_142_ = l_Lasm_Target_workers_elim(v_motive_137_, v_t_boxed_141_, v_h_139_, v_workers_140_);
lean_dec(v_workers_140_);
return v_res_142_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_vercelEdge_elim___redArg(lean_object* v_vercelEdge_143_){
_start:
{
lean_inc(v_vercelEdge_143_);
return v_vercelEdge_143_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_vercelEdge_elim___redArg___boxed(lean_object* v_vercelEdge_144_){
_start:
{
lean_object* v_res_145_; 
v_res_145_ = l_Lasm_Target_vercelEdge_elim___redArg(v_vercelEdge_144_);
lean_dec(v_vercelEdge_144_);
return v_res_145_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_vercelEdge_elim(lean_object* v_motive_146_, uint8_t v_t_147_, lean_object* v_h_148_, lean_object* v_vercelEdge_149_){
_start:
{
lean_inc(v_vercelEdge_149_);
return v_vercelEdge_149_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_vercelEdge_elim___boxed(lean_object* v_motive_150_, lean_object* v_t_151_, lean_object* v_h_152_, lean_object* v_vercelEdge_153_){
_start:
{
uint8_t v_t_boxed_154_; lean_object* v_res_155_; 
v_t_boxed_154_ = lean_unbox(v_t_151_);
v_res_155_ = l_Lasm_Target_vercelEdge_elim(v_motive_150_, v_t_boxed_154_, v_h_152_, v_vercelEdge_153_);
lean_dec(v_vercelEdge_153_);
return v_res_155_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_netlifyEdge_elim___redArg(lean_object* v_netlifyEdge_156_){
_start:
{
lean_inc(v_netlifyEdge_156_);
return v_netlifyEdge_156_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_netlifyEdge_elim___redArg___boxed(lean_object* v_netlifyEdge_157_){
_start:
{
lean_object* v_res_158_; 
v_res_158_ = l_Lasm_Target_netlifyEdge_elim___redArg(v_netlifyEdge_157_);
lean_dec(v_netlifyEdge_157_);
return v_res_158_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_netlifyEdge_elim(lean_object* v_motive_159_, uint8_t v_t_160_, lean_object* v_h_161_, lean_object* v_netlifyEdge_162_){
_start:
{
lean_inc(v_netlifyEdge_162_);
return v_netlifyEdge_162_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_netlifyEdge_elim___boxed(lean_object* v_motive_163_, lean_object* v_t_164_, lean_object* v_h_165_, lean_object* v_netlifyEdge_166_){
_start:
{
uint8_t v_t_boxed_167_; lean_object* v_res_168_; 
v_t_boxed_167_ = lean_unbox(v_t_164_);
v_res_168_ = l_Lasm_Target_netlifyEdge_elim(v_motive_163_, v_t_boxed_167_, v_h_165_, v_netlifyEdge_166_);
lean_dec(v_netlifyEdge_166_);
return v_res_168_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_bun_elim___redArg(lean_object* v_bun_169_){
_start:
{
lean_inc(v_bun_169_);
return v_bun_169_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_bun_elim___redArg___boxed(lean_object* v_bun_170_){
_start:
{
lean_object* v_res_171_; 
v_res_171_ = l_Lasm_Target_bun_elim___redArg(v_bun_170_);
lean_dec(v_bun_170_);
return v_res_171_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_bun_elim(lean_object* v_motive_172_, uint8_t v_t_173_, lean_object* v_h_174_, lean_object* v_bun_175_){
_start:
{
lean_inc(v_bun_175_);
return v_bun_175_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_bun_elim___boxed(lean_object* v_motive_176_, lean_object* v_t_177_, lean_object* v_h_178_, lean_object* v_bun_179_){
_start:
{
uint8_t v_t_boxed_180_; lean_object* v_res_181_; 
v_t_boxed_180_ = lean_unbox(v_t_177_);
v_res_181_ = l_Lasm_Target_bun_elim(v_motive_176_, v_t_boxed_180_, v_h_178_, v_bun_179_);
lean_dec(v_bun_179_);
return v_res_181_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_deno_elim___redArg(lean_object* v_deno_182_){
_start:
{
lean_inc(v_deno_182_);
return v_deno_182_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_deno_elim___redArg___boxed(lean_object* v_deno_183_){
_start:
{
lean_object* v_res_184_; 
v_res_184_ = l_Lasm_Target_deno_elim___redArg(v_deno_183_);
lean_dec(v_deno_183_);
return v_res_184_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_deno_elim(lean_object* v_motive_185_, uint8_t v_t_186_, lean_object* v_h_187_, lean_object* v_deno_188_){
_start:
{
lean_inc(v_deno_188_);
return v_deno_188_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_deno_elim___boxed(lean_object* v_motive_189_, lean_object* v_t_190_, lean_object* v_h_191_, lean_object* v_deno_192_){
_start:
{
uint8_t v_t_boxed_193_; lean_object* v_res_194_; 
v_t_boxed_193_ = lean_unbox(v_t_190_);
v_res_194_ = l_Lasm_Target_deno_elim(v_motive_189_, v_t_boxed_193_, v_h_191_, v_deno_192_);
lean_dec(v_deno_192_);
return v_res_194_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_denoDeploy_elim___redArg(lean_object* v_denoDeploy_195_){
_start:
{
lean_inc(v_denoDeploy_195_);
return v_denoDeploy_195_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_denoDeploy_elim___redArg___boxed(lean_object* v_denoDeploy_196_){
_start:
{
lean_object* v_res_197_; 
v_res_197_ = l_Lasm_Target_denoDeploy_elim___redArg(v_denoDeploy_196_);
lean_dec(v_denoDeploy_196_);
return v_res_197_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_denoDeploy_elim(lean_object* v_motive_198_, uint8_t v_t_199_, lean_object* v_h_200_, lean_object* v_denoDeploy_201_){
_start:
{
lean_inc(v_denoDeploy_201_);
return v_denoDeploy_201_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_denoDeploy_elim___boxed(lean_object* v_motive_202_, lean_object* v_t_203_, lean_object* v_h_204_, lean_object* v_denoDeploy_205_){
_start:
{
uint8_t v_t_boxed_206_; lean_object* v_res_207_; 
v_t_boxed_206_ = lean_unbox(v_t_203_);
v_res_207_ = l_Lasm_Target_denoDeploy_elim(v_motive_202_, v_t_boxed_206_, v_h_204_, v_denoDeploy_205_);
lean_dec(v_denoDeploy_205_);
return v_res_207_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_supabaseEdge_elim___redArg(lean_object* v_supabaseEdge_208_){
_start:
{
lean_inc(v_supabaseEdge_208_);
return v_supabaseEdge_208_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_supabaseEdge_elim___redArg___boxed(lean_object* v_supabaseEdge_209_){
_start:
{
lean_object* v_res_210_; 
v_res_210_ = l_Lasm_Target_supabaseEdge_elim___redArg(v_supabaseEdge_209_);
lean_dec(v_supabaseEdge_209_);
return v_res_210_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_supabaseEdge_elim(lean_object* v_motive_211_, uint8_t v_t_212_, lean_object* v_h_213_, lean_object* v_supabaseEdge_214_){
_start:
{
lean_inc(v_supabaseEdge_214_);
return v_supabaseEdge_214_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_supabaseEdge_elim___boxed(lean_object* v_motive_215_, lean_object* v_t_216_, lean_object* v_h_217_, lean_object* v_supabaseEdge_218_){
_start:
{
uint8_t v_t_boxed_219_; lean_object* v_res_220_; 
v_t_boxed_219_ = lean_unbox(v_t_216_);
v_res_220_ = l_Lasm_Target_supabaseEdge_elim(v_motive_215_, v_t_boxed_219_, v_h_217_, v_supabaseEdge_218_);
lean_dec(v_supabaseEdge_218_);
return v_res_220_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_wasi_elim___redArg(lean_object* v_wasi_221_){
_start:
{
lean_inc(v_wasi_221_);
return v_wasi_221_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_wasi_elim___redArg___boxed(lean_object* v_wasi_222_){
_start:
{
lean_object* v_res_223_; 
v_res_223_ = l_Lasm_Target_wasi_elim___redArg(v_wasi_222_);
lean_dec(v_wasi_222_);
return v_res_223_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_wasi_elim(lean_object* v_motive_224_, uint8_t v_t_225_, lean_object* v_h_226_, lean_object* v_wasi_227_){
_start:
{
lean_inc(v_wasi_227_);
return v_wasi_227_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_wasi_elim___boxed(lean_object* v_motive_228_, lean_object* v_t_229_, lean_object* v_h_230_, lean_object* v_wasi_231_){
_start:
{
uint8_t v_t_boxed_232_; lean_object* v_res_233_; 
v_t_boxed_232_ = lean_unbox(v_t_229_);
v_res_233_ = l_Lasm_Target_wasi_elim(v_motive_228_, v_t_boxed_232_, v_h_230_, v_wasi_231_);
lean_dec(v_wasi_231_);
return v_res_233_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_fastly_elim___redArg(lean_object* v_fastly_234_){
_start:
{
lean_inc(v_fastly_234_);
return v_fastly_234_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_fastly_elim___redArg___boxed(lean_object* v_fastly_235_){
_start:
{
lean_object* v_res_236_; 
v_res_236_ = l_Lasm_Target_fastly_elim___redArg(v_fastly_235_);
lean_dec(v_fastly_235_);
return v_res_236_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_fastly_elim(lean_object* v_motive_237_, uint8_t v_t_238_, lean_object* v_h_239_, lean_object* v_fastly_240_){
_start:
{
lean_inc(v_fastly_240_);
return v_fastly_240_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_fastly_elim___boxed(lean_object* v_motive_241_, lean_object* v_t_242_, lean_object* v_h_243_, lean_object* v_fastly_244_){
_start:
{
uint8_t v_t_boxed_245_; lean_object* v_res_246_; 
v_t_boxed_245_ = lean_unbox(v_t_242_);
v_res_246_ = l_Lasm_Target_fastly_elim(v_motive_241_, v_t_boxed_245_, v_h_243_, v_fastly_244_);
lean_dec(v_fastly_244_);
return v_res_246_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_wasiHttp_elim___redArg(lean_object* v_wasiHttp_247_){
_start:
{
lean_inc(v_wasiHttp_247_);
return v_wasiHttp_247_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_wasiHttp_elim___redArg___boxed(lean_object* v_wasiHttp_248_){
_start:
{
lean_object* v_res_249_; 
v_res_249_ = l_Lasm_Target_wasiHttp_elim___redArg(v_wasiHttp_248_);
lean_dec(v_wasiHttp_248_);
return v_res_249_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_wasiHttp_elim(lean_object* v_motive_250_, uint8_t v_t_251_, lean_object* v_h_252_, lean_object* v_wasiHttp_253_){
_start:
{
lean_inc(v_wasiHttp_253_);
return v_wasiHttp_253_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_wasiHttp_elim___boxed(lean_object* v_motive_254_, lean_object* v_t_255_, lean_object* v_h_256_, lean_object* v_wasiHttp_257_){
_start:
{
uint8_t v_t_boxed_258_; lean_object* v_res_259_; 
v_t_boxed_258_ = lean_unbox(v_t_255_);
v_res_259_ = l_Lasm_Target_wasiHttp_elim(v_motive_254_, v_t_boxed_258_, v_h_256_, v_wasiHttp_257_);
lean_dec(v_wasiHttp_257_);
return v_res_259_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_ic_elim___redArg(lean_object* v_ic_260_){
_start:
{
lean_inc(v_ic_260_);
return v_ic_260_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_ic_elim___redArg___boxed(lean_object* v_ic_261_){
_start:
{
lean_object* v_res_262_; 
v_res_262_ = l_Lasm_Target_ic_elim___redArg(v_ic_261_);
lean_dec(v_ic_261_);
return v_res_262_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_ic_elim(lean_object* v_motive_263_, uint8_t v_t_264_, lean_object* v_h_265_, lean_object* v_ic_266_){
_start:
{
lean_inc(v_ic_266_);
return v_ic_266_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_ic_elim___boxed(lean_object* v_motive_267_, lean_object* v_t_268_, lean_object* v_h_269_, lean_object* v_ic_270_){
_start:
{
uint8_t v_t_boxed_271_; lean_object* v_res_272_; 
v_t_boxed_271_ = lean_unbox(v_t_268_);
v_res_272_ = l_Lasm_Target_ic_elim(v_motive_267_, v_t_boxed_271_, v_h_269_, v_ic_270_);
lean_dec(v_ic_270_);
return v_res_272_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_browser_elim___redArg(lean_object* v_browser_273_){
_start:
{
lean_inc(v_browser_273_);
return v_browser_273_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_browser_elim___redArg___boxed(lean_object* v_browser_274_){
_start:
{
lean_object* v_res_275_; 
v_res_275_ = l_Lasm_Target_browser_elim___redArg(v_browser_274_);
lean_dec(v_browser_274_);
return v_res_275_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_browser_elim(lean_object* v_motive_276_, uint8_t v_t_277_, lean_object* v_h_278_, lean_object* v_browser_279_){
_start:
{
lean_inc(v_browser_279_);
return v_browser_279_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_browser_elim___boxed(lean_object* v_motive_280_, lean_object* v_t_281_, lean_object* v_h_282_, lean_object* v_browser_283_){
_start:
{
uint8_t v_t_boxed_284_; lean_object* v_res_285_; 
v_t_boxed_284_ = lean_unbox(v_t_281_);
v_res_285_ = l_Lasm_Target_browser_elim(v_motive_280_, v_t_boxed_284_, v_h_282_, v_browser_283_);
lean_dec(v_browser_283_);
return v_res_285_;
}
}
LEAN_EXPORT uint8_t l_Lasm_Target_ofNat(lean_object* v_n_286_){
_start:
{
lean_object* v___x_287_; uint8_t v___x_288_; 
v___x_287_ = lean_unsigned_to_nat(8u);
v___x_288_ = lean_nat_dec_le(v_n_286_, v___x_287_);
if (v___x_288_ == 0)
{
lean_object* v___x_289_; uint8_t v___x_290_; 
v___x_289_ = lean_unsigned_to_nat(13u);
v___x_290_ = lean_nat_dec_le(v_n_286_, v___x_289_);
if (v___x_290_ == 0)
{
lean_object* v___x_291_; uint8_t v___x_292_; 
v___x_291_ = lean_unsigned_to_nat(15u);
v___x_292_ = lean_nat_dec_le(v_n_286_, v___x_291_);
if (v___x_292_ == 0)
{
lean_object* v___x_293_; uint8_t v___x_294_; 
v___x_293_ = lean_unsigned_to_nat(16u);
v___x_294_ = lean_nat_dec_le(v_n_286_, v___x_293_);
if (v___x_294_ == 0)
{
lean_object* v___x_295_; uint8_t v___x_296_; 
v___x_295_ = lean_unsigned_to_nat(17u);
v___x_296_ = lean_nat_dec_le(v_n_286_, v___x_295_);
if (v___x_296_ == 0)
{
uint8_t v___x_297_; 
v___x_297_ = 18;
return v___x_297_;
}
else
{
uint8_t v___x_298_; 
v___x_298_ = 17;
return v___x_298_;
}
}
else
{
uint8_t v___x_299_; 
v___x_299_ = 16;
return v___x_299_;
}
}
else
{
lean_object* v___x_300_; uint8_t v___x_301_; 
v___x_300_ = lean_unsigned_to_nat(14u);
v___x_301_ = lean_nat_dec_le(v_n_286_, v___x_300_);
if (v___x_301_ == 0)
{
uint8_t v___x_302_; 
v___x_302_ = 15;
return v___x_302_;
}
else
{
uint8_t v___x_303_; 
v___x_303_ = 14;
return v___x_303_;
}
}
}
else
{
lean_object* v___x_304_; uint8_t v___x_305_; 
v___x_304_ = lean_unsigned_to_nat(10u);
v___x_305_ = lean_nat_dec_le(v_n_286_, v___x_304_);
if (v___x_305_ == 0)
{
lean_object* v___x_306_; uint8_t v___x_307_; 
v___x_306_ = lean_unsigned_to_nat(11u);
v___x_307_ = lean_nat_dec_le(v_n_286_, v___x_306_);
if (v___x_307_ == 0)
{
lean_object* v___x_308_; uint8_t v___x_309_; 
v___x_308_ = lean_unsigned_to_nat(12u);
v___x_309_ = lean_nat_dec_le(v_n_286_, v___x_308_);
if (v___x_309_ == 0)
{
uint8_t v___x_310_; 
v___x_310_ = 13;
return v___x_310_;
}
else
{
uint8_t v___x_311_; 
v___x_311_ = 12;
return v___x_311_;
}
}
else
{
uint8_t v___x_312_; 
v___x_312_ = 11;
return v___x_312_;
}
}
else
{
lean_object* v___x_313_; uint8_t v___x_314_; 
v___x_313_ = lean_unsigned_to_nat(9u);
v___x_314_ = lean_nat_dec_le(v_n_286_, v___x_313_);
if (v___x_314_ == 0)
{
uint8_t v___x_315_; 
v___x_315_ = 10;
return v___x_315_;
}
else
{
uint8_t v___x_316_; 
v___x_316_ = 9;
return v___x_316_;
}
}
}
}
else
{
lean_object* v___x_317_; uint8_t v___x_318_; 
v___x_317_ = lean_unsigned_to_nat(3u);
v___x_318_ = lean_nat_dec_le(v_n_286_, v___x_317_);
if (v___x_318_ == 0)
{
lean_object* v___x_319_; uint8_t v___x_320_; 
v___x_319_ = lean_unsigned_to_nat(5u);
v___x_320_ = lean_nat_dec_le(v_n_286_, v___x_319_);
if (v___x_320_ == 0)
{
lean_object* v___x_321_; uint8_t v___x_322_; 
v___x_321_ = lean_unsigned_to_nat(6u);
v___x_322_ = lean_nat_dec_le(v_n_286_, v___x_321_);
if (v___x_322_ == 0)
{
lean_object* v___x_323_; uint8_t v___x_324_; 
v___x_323_ = lean_unsigned_to_nat(7u);
v___x_324_ = lean_nat_dec_le(v_n_286_, v___x_323_);
if (v___x_324_ == 0)
{
uint8_t v___x_325_; 
v___x_325_ = 8;
return v___x_325_;
}
else
{
uint8_t v___x_326_; 
v___x_326_ = 7;
return v___x_326_;
}
}
else
{
uint8_t v___x_327_; 
v___x_327_ = 6;
return v___x_327_;
}
}
else
{
lean_object* v___x_328_; uint8_t v___x_329_; 
v___x_328_ = lean_unsigned_to_nat(4u);
v___x_329_ = lean_nat_dec_le(v_n_286_, v___x_328_);
if (v___x_329_ == 0)
{
uint8_t v___x_330_; 
v___x_330_ = 5;
return v___x_330_;
}
else
{
uint8_t v___x_331_; 
v___x_331_ = 4;
return v___x_331_;
}
}
}
else
{
lean_object* v___x_332_; uint8_t v___x_333_; 
v___x_332_ = lean_unsigned_to_nat(1u);
v___x_333_ = lean_nat_dec_le(v_n_286_, v___x_332_);
if (v___x_333_ == 0)
{
lean_object* v___x_334_; uint8_t v___x_335_; 
v___x_334_ = lean_unsigned_to_nat(2u);
v___x_335_ = lean_nat_dec_le(v_n_286_, v___x_334_);
if (v___x_335_ == 0)
{
uint8_t v___x_336_; 
v___x_336_ = 3;
return v___x_336_;
}
else
{
uint8_t v___x_337_; 
v___x_337_ = 2;
return v___x_337_;
}
}
else
{
lean_object* v___x_338_; uint8_t v___x_339_; 
v___x_338_ = lean_unsigned_to_nat(0u);
v___x_339_ = lean_nat_dec_le(v_n_286_, v___x_338_);
if (v___x_339_ == 0)
{
uint8_t v___x_340_; 
v___x_340_ = 1;
return v___x_340_;
}
else
{
uint8_t v___x_341_; 
v___x_341_ = 0;
return v___x_341_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_ofNat___boxed(lean_object* v_n_342_){
_start:
{
uint8_t v_res_343_; lean_object* v_r_344_; 
v_res_343_ = l_Lasm_Target_ofNat(v_n_342_);
lean_dec(v_n_342_);
v_r_344_ = lean_box(v_res_343_);
return v_r_344_;
}
}
LEAN_EXPORT uint8_t l_Lasm_instDecidableEqTarget(uint8_t v_x_345_, uint8_t v_y_346_){
_start:
{
lean_object* v___x_347_; lean_object* v___x_348_; uint8_t v___x_349_; 
v___x_347_ = l_Lasm_Target_ctorIdx(v_x_345_);
v___x_348_ = l_Lasm_Target_ctorIdx(v_y_346_);
v___x_349_ = lean_nat_dec_eq(v___x_347_, v___x_348_);
lean_dec(v___x_348_);
lean_dec(v___x_347_);
return v___x_349_;
}
}
LEAN_EXPORT lean_object* l_Lasm_instDecidableEqTarget___boxed(lean_object* v_x_350_, lean_object* v_y_351_){
_start:
{
uint8_t v_x_20__boxed_352_; uint8_t v_y_21__boxed_353_; uint8_t v_res_354_; lean_object* v_r_355_; 
v_x_20__boxed_352_ = lean_unbox(v_x_350_);
v_y_21__boxed_353_ = lean_unbox(v_y_351_);
v_res_354_ = l_Lasm_instDecidableEqTarget(v_x_20__boxed_352_, v_y_21__boxed_353_);
v_r_355_ = lean_box(v_res_354_);
return v_r_355_;
}
}
static lean_object* _init_l_Lasm_instReprTarget_repr___closed__38(void){
_start:
{
lean_object* v___x_413_; lean_object* v___x_414_; 
v___x_413_ = lean_unsigned_to_nat(2u);
v___x_414_ = lean_nat_to_int(v___x_413_);
return v___x_414_;
}
}
static lean_object* _init_l_Lasm_instReprTarget_repr___closed__39(void){
_start:
{
lean_object* v___x_415_; lean_object* v___x_416_; 
v___x_415_ = lean_unsigned_to_nat(1u);
v___x_416_ = lean_nat_to_int(v___x_415_);
return v___x_416_;
}
}
LEAN_EXPORT lean_object* l_Lasm_instReprTarget_repr(uint8_t v_x_417_, lean_object* v_prec_418_){
_start:
{
lean_object* v___y_420_; lean_object* v___y_427_; lean_object* v___y_434_; lean_object* v___y_441_; lean_object* v___y_448_; lean_object* v___y_455_; lean_object* v___y_462_; lean_object* v___y_469_; lean_object* v___y_476_; lean_object* v___y_483_; lean_object* v___y_490_; lean_object* v___y_497_; lean_object* v___y_504_; lean_object* v___y_511_; lean_object* v___y_518_; lean_object* v___y_525_; lean_object* v___y_532_; lean_object* v___y_539_; lean_object* v___y_546_; 
switch(v_x_417_)
{
case 0:
{
lean_object* v___x_552_; uint8_t v___x_553_; 
v___x_552_ = lean_unsigned_to_nat(1024u);
v___x_553_ = lean_nat_dec_le(v___x_552_, v_prec_418_);
if (v___x_553_ == 0)
{
lean_object* v___x_554_; 
v___x_554_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_420_ = v___x_554_;
goto v___jp_419_;
}
else
{
lean_object* v___x_555_; 
v___x_555_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_420_ = v___x_555_;
goto v___jp_419_;
}
}
case 1:
{
lean_object* v___x_556_; uint8_t v___x_557_; 
v___x_556_ = lean_unsigned_to_nat(1024u);
v___x_557_ = lean_nat_dec_le(v___x_556_, v_prec_418_);
if (v___x_557_ == 0)
{
lean_object* v___x_558_; 
v___x_558_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_427_ = v___x_558_;
goto v___jp_426_;
}
else
{
lean_object* v___x_559_; 
v___x_559_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_427_ = v___x_559_;
goto v___jp_426_;
}
}
case 2:
{
lean_object* v___x_560_; uint8_t v___x_561_; 
v___x_560_ = lean_unsigned_to_nat(1024u);
v___x_561_ = lean_nat_dec_le(v___x_560_, v_prec_418_);
if (v___x_561_ == 0)
{
lean_object* v___x_562_; 
v___x_562_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_434_ = v___x_562_;
goto v___jp_433_;
}
else
{
lean_object* v___x_563_; 
v___x_563_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_434_ = v___x_563_;
goto v___jp_433_;
}
}
case 3:
{
lean_object* v___x_564_; uint8_t v___x_565_; 
v___x_564_ = lean_unsigned_to_nat(1024u);
v___x_565_ = lean_nat_dec_le(v___x_564_, v_prec_418_);
if (v___x_565_ == 0)
{
lean_object* v___x_566_; 
v___x_566_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_441_ = v___x_566_;
goto v___jp_440_;
}
else
{
lean_object* v___x_567_; 
v___x_567_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_441_ = v___x_567_;
goto v___jp_440_;
}
}
case 4:
{
lean_object* v___x_568_; uint8_t v___x_569_; 
v___x_568_ = lean_unsigned_to_nat(1024u);
v___x_569_ = lean_nat_dec_le(v___x_568_, v_prec_418_);
if (v___x_569_ == 0)
{
lean_object* v___x_570_; 
v___x_570_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_448_ = v___x_570_;
goto v___jp_447_;
}
else
{
lean_object* v___x_571_; 
v___x_571_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_448_ = v___x_571_;
goto v___jp_447_;
}
}
case 5:
{
lean_object* v___x_572_; uint8_t v___x_573_; 
v___x_572_ = lean_unsigned_to_nat(1024u);
v___x_573_ = lean_nat_dec_le(v___x_572_, v_prec_418_);
if (v___x_573_ == 0)
{
lean_object* v___x_574_; 
v___x_574_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_455_ = v___x_574_;
goto v___jp_454_;
}
else
{
lean_object* v___x_575_; 
v___x_575_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_455_ = v___x_575_;
goto v___jp_454_;
}
}
case 6:
{
lean_object* v___x_576_; uint8_t v___x_577_; 
v___x_576_ = lean_unsigned_to_nat(1024u);
v___x_577_ = lean_nat_dec_le(v___x_576_, v_prec_418_);
if (v___x_577_ == 0)
{
lean_object* v___x_578_; 
v___x_578_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_462_ = v___x_578_;
goto v___jp_461_;
}
else
{
lean_object* v___x_579_; 
v___x_579_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_462_ = v___x_579_;
goto v___jp_461_;
}
}
case 7:
{
lean_object* v___x_580_; uint8_t v___x_581_; 
v___x_580_ = lean_unsigned_to_nat(1024u);
v___x_581_ = lean_nat_dec_le(v___x_580_, v_prec_418_);
if (v___x_581_ == 0)
{
lean_object* v___x_582_; 
v___x_582_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_469_ = v___x_582_;
goto v___jp_468_;
}
else
{
lean_object* v___x_583_; 
v___x_583_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_469_ = v___x_583_;
goto v___jp_468_;
}
}
case 8:
{
lean_object* v___x_584_; uint8_t v___x_585_; 
v___x_584_ = lean_unsigned_to_nat(1024u);
v___x_585_ = lean_nat_dec_le(v___x_584_, v_prec_418_);
if (v___x_585_ == 0)
{
lean_object* v___x_586_; 
v___x_586_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_476_ = v___x_586_;
goto v___jp_475_;
}
else
{
lean_object* v___x_587_; 
v___x_587_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_476_ = v___x_587_;
goto v___jp_475_;
}
}
case 9:
{
lean_object* v___x_588_; uint8_t v___x_589_; 
v___x_588_ = lean_unsigned_to_nat(1024u);
v___x_589_ = lean_nat_dec_le(v___x_588_, v_prec_418_);
if (v___x_589_ == 0)
{
lean_object* v___x_590_; 
v___x_590_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_483_ = v___x_590_;
goto v___jp_482_;
}
else
{
lean_object* v___x_591_; 
v___x_591_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_483_ = v___x_591_;
goto v___jp_482_;
}
}
case 10:
{
lean_object* v___x_592_; uint8_t v___x_593_; 
v___x_592_ = lean_unsigned_to_nat(1024u);
v___x_593_ = lean_nat_dec_le(v___x_592_, v_prec_418_);
if (v___x_593_ == 0)
{
lean_object* v___x_594_; 
v___x_594_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_490_ = v___x_594_;
goto v___jp_489_;
}
else
{
lean_object* v___x_595_; 
v___x_595_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_490_ = v___x_595_;
goto v___jp_489_;
}
}
case 11:
{
lean_object* v___x_596_; uint8_t v___x_597_; 
v___x_596_ = lean_unsigned_to_nat(1024u);
v___x_597_ = lean_nat_dec_le(v___x_596_, v_prec_418_);
if (v___x_597_ == 0)
{
lean_object* v___x_598_; 
v___x_598_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_497_ = v___x_598_;
goto v___jp_496_;
}
else
{
lean_object* v___x_599_; 
v___x_599_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_497_ = v___x_599_;
goto v___jp_496_;
}
}
case 12:
{
lean_object* v___x_600_; uint8_t v___x_601_; 
v___x_600_ = lean_unsigned_to_nat(1024u);
v___x_601_ = lean_nat_dec_le(v___x_600_, v_prec_418_);
if (v___x_601_ == 0)
{
lean_object* v___x_602_; 
v___x_602_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_504_ = v___x_602_;
goto v___jp_503_;
}
else
{
lean_object* v___x_603_; 
v___x_603_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_504_ = v___x_603_;
goto v___jp_503_;
}
}
case 13:
{
lean_object* v___x_604_; uint8_t v___x_605_; 
v___x_604_ = lean_unsigned_to_nat(1024u);
v___x_605_ = lean_nat_dec_le(v___x_604_, v_prec_418_);
if (v___x_605_ == 0)
{
lean_object* v___x_606_; 
v___x_606_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_511_ = v___x_606_;
goto v___jp_510_;
}
else
{
lean_object* v___x_607_; 
v___x_607_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_511_ = v___x_607_;
goto v___jp_510_;
}
}
case 14:
{
lean_object* v___x_608_; uint8_t v___x_609_; 
v___x_608_ = lean_unsigned_to_nat(1024u);
v___x_609_ = lean_nat_dec_le(v___x_608_, v_prec_418_);
if (v___x_609_ == 0)
{
lean_object* v___x_610_; 
v___x_610_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_518_ = v___x_610_;
goto v___jp_517_;
}
else
{
lean_object* v___x_611_; 
v___x_611_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_518_ = v___x_611_;
goto v___jp_517_;
}
}
case 15:
{
lean_object* v___x_612_; uint8_t v___x_613_; 
v___x_612_ = lean_unsigned_to_nat(1024u);
v___x_613_ = lean_nat_dec_le(v___x_612_, v_prec_418_);
if (v___x_613_ == 0)
{
lean_object* v___x_614_; 
v___x_614_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_525_ = v___x_614_;
goto v___jp_524_;
}
else
{
lean_object* v___x_615_; 
v___x_615_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_525_ = v___x_615_;
goto v___jp_524_;
}
}
case 16:
{
lean_object* v___x_616_; uint8_t v___x_617_; 
v___x_616_ = lean_unsigned_to_nat(1024u);
v___x_617_ = lean_nat_dec_le(v___x_616_, v_prec_418_);
if (v___x_617_ == 0)
{
lean_object* v___x_618_; 
v___x_618_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_532_ = v___x_618_;
goto v___jp_531_;
}
else
{
lean_object* v___x_619_; 
v___x_619_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_532_ = v___x_619_;
goto v___jp_531_;
}
}
case 17:
{
lean_object* v___x_620_; uint8_t v___x_621_; 
v___x_620_ = lean_unsigned_to_nat(1024u);
v___x_621_ = lean_nat_dec_le(v___x_620_, v_prec_418_);
if (v___x_621_ == 0)
{
lean_object* v___x_622_; 
v___x_622_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_539_ = v___x_622_;
goto v___jp_538_;
}
else
{
lean_object* v___x_623_; 
v___x_623_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_539_ = v___x_623_;
goto v___jp_538_;
}
}
default: 
{
lean_object* v___x_624_; uint8_t v___x_625_; 
v___x_624_ = lean_unsigned_to_nat(1024u);
v___x_625_ = lean_nat_dec_le(v___x_624_, v_prec_418_);
if (v___x_625_ == 0)
{
lean_object* v___x_626_; 
v___x_626_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__38, &l_Lasm_instReprTarget_repr___closed__38_once, _init_l_Lasm_instReprTarget_repr___closed__38);
v___y_546_ = v___x_626_;
goto v___jp_545_;
}
else
{
lean_object* v___x_627_; 
v___x_627_ = lean_obj_once(&l_Lasm_instReprTarget_repr___closed__39, &l_Lasm_instReprTarget_repr___closed__39_once, _init_l_Lasm_instReprTarget_repr___closed__39);
v___y_546_ = v___x_627_;
goto v___jp_545_;
}
}
}
v___jp_419_:
{
lean_object* v___x_421_; lean_object* v___x_422_; uint8_t v___x_423_; lean_object* v___x_424_; lean_object* v___x_425_; 
v___x_421_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__1));
lean_inc(v___y_420_);
v___x_422_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_422_, 0, v___y_420_);
lean_ctor_set(v___x_422_, 1, v___x_421_);
v___x_423_ = 0;
v___x_424_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_424_, 0, v___x_422_);
lean_ctor_set_uint8(v___x_424_, sizeof(void*)*1, v___x_423_);
v___x_425_ = l_Repr_addAppParen(v___x_424_, v_prec_418_);
return v___x_425_;
}
v___jp_426_:
{
lean_object* v___x_428_; lean_object* v___x_429_; uint8_t v___x_430_; lean_object* v___x_431_; lean_object* v___x_432_; 
v___x_428_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__3));
lean_inc(v___y_427_);
v___x_429_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_429_, 0, v___y_427_);
lean_ctor_set(v___x_429_, 1, v___x_428_);
v___x_430_ = 0;
v___x_431_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_431_, 0, v___x_429_);
lean_ctor_set_uint8(v___x_431_, sizeof(void*)*1, v___x_430_);
v___x_432_ = l_Repr_addAppParen(v___x_431_, v_prec_418_);
return v___x_432_;
}
v___jp_433_:
{
lean_object* v___x_435_; lean_object* v___x_436_; uint8_t v___x_437_; lean_object* v___x_438_; lean_object* v___x_439_; 
v___x_435_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__5));
lean_inc(v___y_434_);
v___x_436_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_436_, 0, v___y_434_);
lean_ctor_set(v___x_436_, 1, v___x_435_);
v___x_437_ = 0;
v___x_438_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_438_, 0, v___x_436_);
lean_ctor_set_uint8(v___x_438_, sizeof(void*)*1, v___x_437_);
v___x_439_ = l_Repr_addAppParen(v___x_438_, v_prec_418_);
return v___x_439_;
}
v___jp_440_:
{
lean_object* v___x_442_; lean_object* v___x_443_; uint8_t v___x_444_; lean_object* v___x_445_; lean_object* v___x_446_; 
v___x_442_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__7));
lean_inc(v___y_441_);
v___x_443_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_443_, 0, v___y_441_);
lean_ctor_set(v___x_443_, 1, v___x_442_);
v___x_444_ = 0;
v___x_445_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_445_, 0, v___x_443_);
lean_ctor_set_uint8(v___x_445_, sizeof(void*)*1, v___x_444_);
v___x_446_ = l_Repr_addAppParen(v___x_445_, v_prec_418_);
return v___x_446_;
}
v___jp_447_:
{
lean_object* v___x_449_; lean_object* v___x_450_; uint8_t v___x_451_; lean_object* v___x_452_; lean_object* v___x_453_; 
v___x_449_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__9));
lean_inc(v___y_448_);
v___x_450_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_450_, 0, v___y_448_);
lean_ctor_set(v___x_450_, 1, v___x_449_);
v___x_451_ = 0;
v___x_452_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_452_, 0, v___x_450_);
lean_ctor_set_uint8(v___x_452_, sizeof(void*)*1, v___x_451_);
v___x_453_ = l_Repr_addAppParen(v___x_452_, v_prec_418_);
return v___x_453_;
}
v___jp_454_:
{
lean_object* v___x_456_; lean_object* v___x_457_; uint8_t v___x_458_; lean_object* v___x_459_; lean_object* v___x_460_; 
v___x_456_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__11));
lean_inc(v___y_455_);
v___x_457_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_457_, 0, v___y_455_);
lean_ctor_set(v___x_457_, 1, v___x_456_);
v___x_458_ = 0;
v___x_459_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_459_, 0, v___x_457_);
lean_ctor_set_uint8(v___x_459_, sizeof(void*)*1, v___x_458_);
v___x_460_ = l_Repr_addAppParen(v___x_459_, v_prec_418_);
return v___x_460_;
}
v___jp_461_:
{
lean_object* v___x_463_; lean_object* v___x_464_; uint8_t v___x_465_; lean_object* v___x_466_; lean_object* v___x_467_; 
v___x_463_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__13));
lean_inc(v___y_462_);
v___x_464_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_464_, 0, v___y_462_);
lean_ctor_set(v___x_464_, 1, v___x_463_);
v___x_465_ = 0;
v___x_466_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_466_, 0, v___x_464_);
lean_ctor_set_uint8(v___x_466_, sizeof(void*)*1, v___x_465_);
v___x_467_ = l_Repr_addAppParen(v___x_466_, v_prec_418_);
return v___x_467_;
}
v___jp_468_:
{
lean_object* v___x_470_; lean_object* v___x_471_; uint8_t v___x_472_; lean_object* v___x_473_; lean_object* v___x_474_; 
v___x_470_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__15));
lean_inc(v___y_469_);
v___x_471_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_471_, 0, v___y_469_);
lean_ctor_set(v___x_471_, 1, v___x_470_);
v___x_472_ = 0;
v___x_473_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_473_, 0, v___x_471_);
lean_ctor_set_uint8(v___x_473_, sizeof(void*)*1, v___x_472_);
v___x_474_ = l_Repr_addAppParen(v___x_473_, v_prec_418_);
return v___x_474_;
}
v___jp_475_:
{
lean_object* v___x_477_; lean_object* v___x_478_; uint8_t v___x_479_; lean_object* v___x_480_; lean_object* v___x_481_; 
v___x_477_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__17));
lean_inc(v___y_476_);
v___x_478_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_478_, 0, v___y_476_);
lean_ctor_set(v___x_478_, 1, v___x_477_);
v___x_479_ = 0;
v___x_480_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_480_, 0, v___x_478_);
lean_ctor_set_uint8(v___x_480_, sizeof(void*)*1, v___x_479_);
v___x_481_ = l_Repr_addAppParen(v___x_480_, v_prec_418_);
return v___x_481_;
}
v___jp_482_:
{
lean_object* v___x_484_; lean_object* v___x_485_; uint8_t v___x_486_; lean_object* v___x_487_; lean_object* v___x_488_; 
v___x_484_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__19));
lean_inc(v___y_483_);
v___x_485_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_485_, 0, v___y_483_);
lean_ctor_set(v___x_485_, 1, v___x_484_);
v___x_486_ = 0;
v___x_487_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_487_, 0, v___x_485_);
lean_ctor_set_uint8(v___x_487_, sizeof(void*)*1, v___x_486_);
v___x_488_ = l_Repr_addAppParen(v___x_487_, v_prec_418_);
return v___x_488_;
}
v___jp_489_:
{
lean_object* v___x_491_; lean_object* v___x_492_; uint8_t v___x_493_; lean_object* v___x_494_; lean_object* v___x_495_; 
v___x_491_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__21));
lean_inc(v___y_490_);
v___x_492_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_492_, 0, v___y_490_);
lean_ctor_set(v___x_492_, 1, v___x_491_);
v___x_493_ = 0;
v___x_494_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_494_, 0, v___x_492_);
lean_ctor_set_uint8(v___x_494_, sizeof(void*)*1, v___x_493_);
v___x_495_ = l_Repr_addAppParen(v___x_494_, v_prec_418_);
return v___x_495_;
}
v___jp_496_:
{
lean_object* v___x_498_; lean_object* v___x_499_; uint8_t v___x_500_; lean_object* v___x_501_; lean_object* v___x_502_; 
v___x_498_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__23));
lean_inc(v___y_497_);
v___x_499_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_499_, 0, v___y_497_);
lean_ctor_set(v___x_499_, 1, v___x_498_);
v___x_500_ = 0;
v___x_501_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_501_, 0, v___x_499_);
lean_ctor_set_uint8(v___x_501_, sizeof(void*)*1, v___x_500_);
v___x_502_ = l_Repr_addAppParen(v___x_501_, v_prec_418_);
return v___x_502_;
}
v___jp_503_:
{
lean_object* v___x_505_; lean_object* v___x_506_; uint8_t v___x_507_; lean_object* v___x_508_; lean_object* v___x_509_; 
v___x_505_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__25));
lean_inc(v___y_504_);
v___x_506_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_506_, 0, v___y_504_);
lean_ctor_set(v___x_506_, 1, v___x_505_);
v___x_507_ = 0;
v___x_508_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_508_, 0, v___x_506_);
lean_ctor_set_uint8(v___x_508_, sizeof(void*)*1, v___x_507_);
v___x_509_ = l_Repr_addAppParen(v___x_508_, v_prec_418_);
return v___x_509_;
}
v___jp_510_:
{
lean_object* v___x_512_; lean_object* v___x_513_; uint8_t v___x_514_; lean_object* v___x_515_; lean_object* v___x_516_; 
v___x_512_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__27));
lean_inc(v___y_511_);
v___x_513_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_513_, 0, v___y_511_);
lean_ctor_set(v___x_513_, 1, v___x_512_);
v___x_514_ = 0;
v___x_515_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_515_, 0, v___x_513_);
lean_ctor_set_uint8(v___x_515_, sizeof(void*)*1, v___x_514_);
v___x_516_ = l_Repr_addAppParen(v___x_515_, v_prec_418_);
return v___x_516_;
}
v___jp_517_:
{
lean_object* v___x_519_; lean_object* v___x_520_; uint8_t v___x_521_; lean_object* v___x_522_; lean_object* v___x_523_; 
v___x_519_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__29));
lean_inc(v___y_518_);
v___x_520_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_520_, 0, v___y_518_);
lean_ctor_set(v___x_520_, 1, v___x_519_);
v___x_521_ = 0;
v___x_522_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_522_, 0, v___x_520_);
lean_ctor_set_uint8(v___x_522_, sizeof(void*)*1, v___x_521_);
v___x_523_ = l_Repr_addAppParen(v___x_522_, v_prec_418_);
return v___x_523_;
}
v___jp_524_:
{
lean_object* v___x_526_; lean_object* v___x_527_; uint8_t v___x_528_; lean_object* v___x_529_; lean_object* v___x_530_; 
v___x_526_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__31));
lean_inc(v___y_525_);
v___x_527_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_527_, 0, v___y_525_);
lean_ctor_set(v___x_527_, 1, v___x_526_);
v___x_528_ = 0;
v___x_529_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_529_, 0, v___x_527_);
lean_ctor_set_uint8(v___x_529_, sizeof(void*)*1, v___x_528_);
v___x_530_ = l_Repr_addAppParen(v___x_529_, v_prec_418_);
return v___x_530_;
}
v___jp_531_:
{
lean_object* v___x_533_; lean_object* v___x_534_; uint8_t v___x_535_; lean_object* v___x_536_; lean_object* v___x_537_; 
v___x_533_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__33));
lean_inc(v___y_532_);
v___x_534_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_534_, 0, v___y_532_);
lean_ctor_set(v___x_534_, 1, v___x_533_);
v___x_535_ = 0;
v___x_536_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_536_, 0, v___x_534_);
lean_ctor_set_uint8(v___x_536_, sizeof(void*)*1, v___x_535_);
v___x_537_ = l_Repr_addAppParen(v___x_536_, v_prec_418_);
return v___x_537_;
}
v___jp_538_:
{
lean_object* v___x_540_; lean_object* v___x_541_; uint8_t v___x_542_; lean_object* v___x_543_; lean_object* v___x_544_; 
v___x_540_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__35));
lean_inc(v___y_539_);
v___x_541_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_541_, 0, v___y_539_);
lean_ctor_set(v___x_541_, 1, v___x_540_);
v___x_542_ = 0;
v___x_543_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_543_, 0, v___x_541_);
lean_ctor_set_uint8(v___x_543_, sizeof(void*)*1, v___x_542_);
v___x_544_ = l_Repr_addAppParen(v___x_543_, v_prec_418_);
return v___x_544_;
}
v___jp_545_:
{
lean_object* v___x_547_; lean_object* v___x_548_; uint8_t v___x_549_; lean_object* v___x_550_; lean_object* v___x_551_; 
v___x_547_ = ((lean_object*)(l_Lasm_instReprTarget_repr___closed__37));
lean_inc(v___y_546_);
v___x_548_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_548_, 0, v___y_546_);
lean_ctor_set(v___x_548_, 1, v___x_547_);
v___x_549_ = 0;
v___x_550_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_550_, 0, v___x_548_);
lean_ctor_set_uint8(v___x_550_, sizeof(void*)*1, v___x_549_);
v___x_551_ = l_Repr_addAppParen(v___x_550_, v_prec_418_);
return v___x_551_;
}
}
}
LEAN_EXPORT lean_object* l_Lasm_instReprTarget_repr___boxed(lean_object* v_x_628_, lean_object* v_prec_629_){
_start:
{
uint8_t v_x_1035__boxed_630_; lean_object* v_res_631_; 
v_x_1035__boxed_630_ = lean_unbox(v_x_628_);
v_res_631_ = l_Lasm_instReprTarget_repr(v_x_1035__boxed_630_, v_prec_629_);
lean_dec(v_prec_629_);
return v_res_631_;
}
}
static uint8_t _init_l_Lasm_instInhabitedTarget_default(void){
_start:
{
uint8_t v___x_634_; 
v___x_634_ = 0;
return v___x_634_;
}
}
static uint8_t _init_l_Lasm_instInhabitedTarget(void){
_start:
{
uint8_t v___x_635_; 
v___x_635_ = 0;
return v___x_635_;
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_name(uint8_t v_x_655_){
_start:
{
switch(v_x_655_)
{
case 0:
{
lean_object* v___x_656_; 
v___x_656_ = ((lean_object*)(l_Lasm_Target_name___closed__0));
return v___x_656_;
}
case 1:
{
lean_object* v___x_657_; 
v___x_657_ = ((lean_object*)(l_Lasm_Target_name___closed__1));
return v___x_657_;
}
case 2:
{
lean_object* v___x_658_; 
v___x_658_ = ((lean_object*)(l_Lasm_Target_name___closed__2));
return v___x_658_;
}
case 3:
{
lean_object* v___x_659_; 
v___x_659_ = ((lean_object*)(l_Lasm_Target_name___closed__3));
return v___x_659_;
}
case 4:
{
lean_object* v___x_660_; 
v___x_660_ = ((lean_object*)(l_Lasm_Target_name___closed__4));
return v___x_660_;
}
case 5:
{
lean_object* v___x_661_; 
v___x_661_ = ((lean_object*)(l_Lasm_Target_name___closed__5));
return v___x_661_;
}
case 6:
{
lean_object* v___x_662_; 
v___x_662_ = ((lean_object*)(l_Lasm_Target_name___closed__6));
return v___x_662_;
}
case 7:
{
lean_object* v___x_663_; 
v___x_663_ = ((lean_object*)(l_Lasm_Target_name___closed__7));
return v___x_663_;
}
case 8:
{
lean_object* v___x_664_; 
v___x_664_ = ((lean_object*)(l_Lasm_Target_name___closed__8));
return v___x_664_;
}
case 9:
{
lean_object* v___x_665_; 
v___x_665_ = ((lean_object*)(l_Lasm_Target_name___closed__9));
return v___x_665_;
}
case 10:
{
lean_object* v___x_666_; 
v___x_666_ = ((lean_object*)(l_Lasm_Target_name___closed__10));
return v___x_666_;
}
case 11:
{
lean_object* v___x_667_; 
v___x_667_ = ((lean_object*)(l_Lasm_Target_name___closed__11));
return v___x_667_;
}
case 12:
{
lean_object* v___x_668_; 
v___x_668_ = ((lean_object*)(l_Lasm_Target_name___closed__12));
return v___x_668_;
}
case 13:
{
lean_object* v___x_669_; 
v___x_669_ = ((lean_object*)(l_Lasm_Target_name___closed__13));
return v___x_669_;
}
case 14:
{
lean_object* v___x_670_; 
v___x_670_ = ((lean_object*)(l_Lasm_Target_name___closed__14));
return v___x_670_;
}
case 15:
{
lean_object* v___x_671_; 
v___x_671_ = ((lean_object*)(l_Lasm_Target_name___closed__15));
return v___x_671_;
}
case 16:
{
lean_object* v___x_672_; 
v___x_672_ = ((lean_object*)(l_Lasm_Target_name___closed__16));
return v___x_672_;
}
case 17:
{
lean_object* v___x_673_; 
v___x_673_ = ((lean_object*)(l_Lasm_Target_name___closed__17));
return v___x_673_;
}
default: 
{
lean_object* v___x_674_; 
v___x_674_ = ((lean_object*)(l_Lasm_Target_name___closed__18));
return v___x_674_;
}
}
}
}
LEAN_EXPORT lean_object* l_Lasm_Target_name___boxed(lean_object* v_x_675_){
_start:
{
uint8_t v_x_175__boxed_676_; lean_object* v_res_677_; 
v_x_175__boxed_676_ = lean_unbox(v_x_675_);
v_res_677_ = l_Lasm_Target_name(v_x_175__boxed_676_);
return v_res_677_;
}
}
LEAN_EXPORT lean_object* l___private_Lasm_Target_0__Lasm_stamped___boxed(lean_object* v_a_00___x40___internal___hyg_681_){
_start:
{
uint8_t v_res_682_; lean_object* v_r_683_; 
v_res_682_ = lasm_target(v_a_00___x40___internal___hyg_681_);
v_r_683_ = lean_box(v_res_682_);
return v_r_683_;
}
}
static uint8_t _init_l_Lasm_target___closed__0(void){
_start:
{
lean_object* v___x_684_; uint8_t v___x_685_; 
v___x_684_ = lean_box(0);
v___x_685_ = lasm_target(v___x_684_);
return v___x_685_;
}
}
static uint8_t _init_l_Lasm_target(void){
_start:
{
uint8_t v___x_686_; 
v___x_686_ = lean_uint8_once(&l_Lasm_target___closed__0, &l_Lasm_target___closed__0_once, _init_l_Lasm_target___closed__0);
return v___x_686_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_Lasm_Target(uint8_t builtin) {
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
l_Lasm_instInhabitedTarget_default = _init_l_Lasm_instInhabitedTarget_default();
l_Lasm_instInhabitedTarget = _init_l_Lasm_instInhabitedTarget();
l_Lasm_target = _init_l_Lasm_target();
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
