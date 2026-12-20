/* Sprint 6 leaf functions (main/tak1_s6_leaf_g0_mno) */
#include "ps2_types.h"

#if defined(__mips__)
#define AV1_U8P(x) ((u8 *)(x))
#else
#define AV1_U8P(x) ((u8 *)(u64)(x))
#endif

extern s32 av1_s6lf_g_00421628_s32_g0m;
extern u8 av1_s6lf_g_00428a64_u8_g0m;
extern s32 av1_s6lf_g_0042ad48_s32_g0m;
extern s32 av1_s6lf_g_0042ad4c_s32_g0m;
extern f32 av1_s6lf_g_0042b860_f32_g0m;
extern s32 av1_s6lf_g_0042c860_s32_g0m;
extern s32 av1_s6lf_g_0042c864_s32_g0m;

/* 0x00115448 (20B) */
void av1_s6lf_00115448_v_o0_uI(s32 a0, s32 a1) { (void)a0; *((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(av1_s6lf_g_00421628_s32_g0m) + (20960)))) + (68))) = a1; }

/* 0x00115460 (20B) */
s32 av1_s6lf_00115460_s32_o0_uI(void) { return *((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(av1_s6lf_g_00421628_s32_g0m) + (20960)))) + (68))); }

/* 0x0013fe98 (52B) */
void * av1_s6lf_0013fe98_cfg_ptr_NuLF(u8 *a0) { s32 l0; s32 l1; s32 l2; l0 = av1_s6lf_g_0042c864_s32_g0m; l1 = *((s32 *)AV1_U8P(a0)); l2 = av1_s6lf_g_0042c860_s32_g0m; if ((((u32)(l1) & (u32)(l0))) == (u32)(l2)) { return ((a0) == 0 ? (0) : ((AV1_U8P(a0) + (512)))); } return NULL; }

/* 0x001ac988 (20B) */
f32 av1_s6lf_001ac988_f_o0_uI(u8 *a0) { return ((*((f32 *)(AV1_U8P(a0) + (284)))) * (av1_s6lf_g_0042b860_f32_g0m)); }

/* 0x0024e170 (20B) */
void av1_s6lf_0024e170_v_o0_uI(void) { av1_s6lf_g_00428a64_u8_g0m = 1; }

/* 0x00302c88 (48B) */
void av1_s6lf_00302c88_v_o0_uI(u8 *a0) { *((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(a0) + (200)))) + (384))) = (s32)(((u32)(((u32)(*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(a0) + (200)))) + (384)))) & (u32)((~(u32)(av1_s6lf_g_0042ad48_s32_g0m))))) & (u32)((~(u32)(av1_s6lf_g_0042ad4c_s32_g0m))))); }

