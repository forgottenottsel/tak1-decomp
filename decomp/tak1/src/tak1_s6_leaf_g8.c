/* Sprint 6 leaf functions (main/tak1_s6_leaf_g8) */
#include "ps2_types.h"

#if defined(__mips__)
#define AV1_U8P(x) ((u8 *)(x))
#else
#define AV1_U8P(x) ((u8 *)(u64)(x))
#endif

extern u8 av1_s6lf_g_003e5e38_u8_a16_g8[16];
extern u8 av1_s6lf_g_003e6e38_u8_a16_g8[16];
extern u8 av1_s6lf_g_00419d80_u8_a16_g8[16];
extern u8 av1_s6lf_g_00419d98_u8_a16_g8[16];
extern u8 av1_s6lf_g_00419db0_u8_a16_g8[16];
extern u8 av1_s6lf_g_00419dc8_u8_a16_g8[16];
extern u8 av1_s6lf_g_00419de0_u8_a16_g8[16];
extern s32 av1_s6lf_g_00433938_s32_a4_g8[4];
extern s32 av1_s6lf_sg_00421628_s32_g8;
extern u8 av1_s6lf_sg_0042162c_u8_g8;
extern s32 av1_s6lf_sg_00421be8_s32_g8;
extern s32 av1_s6lf_sg_00421f38_s32_g8;
extern f32 av1_s6lf_sg_00428184_f32_g8;
extern f32 av1_s6lf_sg_00428194_f32_g8;
extern s32 av1_s6lf_sg_00428890_s32_g8;
extern s32 av1_s6lf_sg_00428a6c_s32_g8;
extern s32 av1_s6lf_sg_00428a80_s32_g8;
extern s32 av1_s6lf_sg_00428b10_s32_g8;
extern s32 av1_s6lf_sg_0042a0ec_s32_g8;
extern s32 av1_s6lf_sg_0042a0f0_s32_g8;
extern f32 av1_s6lf_sg_0042b90c_f32_g8;
extern f32 av1_s6lf_sg_0042b910_f32_g8;
extern f32 av1_s6lf_sg_0042c100_f32_g8;
extern f32 av1_s6lf_sg_0042c104_f32_g8;
extern f32 av1_s6lf_sg_0042c108_f32_g8;
extern u8 av1_s6lf_sg_0042c6c8_u8_a4_g8[4];
extern s32 av1_s6lf_sg_0042cdcc_s32_g8;
extern s32 av1_s6lf_sg_0042cdd0_s32_g8;
extern s32 av1_s6lf_sg_0042cf48_s32_g8;
extern s32 av1_s6lf_sg_0042cf50_s32_g8;
extern s32 av1_s6lf_sg_0042cf58_s32_g8;
extern s32 av1_s6lf_sg_0042cf60_s32_g8;
extern s32 av1_s6lf_sg_0042cf68_s32_g8;
extern s32 av1_s6lf_sg_0042d240_s32_g8;

/* 0x001227f0 (20B) */
s32 av1_s6lf_001227f0_s32_o0_uI(s32 a0) { return ((av1_s6lf_sg_00421be8_s32_g8) + (((a0) * (232)))); }

/* 0x001242a8 (20B) */
s32 av1_s6lf_001242a8_s32_o0_uI_g8a(s32 a0) { (av1_s6lf_g_00433938_s32_a4_g8[0]) = 0; av1_s6lf_sg_0042d240_s32_g8 = 0; return a0; }

/* 0x0016d4a8 (40B) */
s32 av1_s6lf_0016d4a8_cfg_s32_NuLF(void) { s32 l0; s32 l1; s32 l2; s32 p3; s32 l4; s32 l5; l0 = av1_s6lf_sg_00421f38_s32_g8; l1 = *((s32 *)(AV1_U8P(l0) + (596))); p3 = 0; if ((l1) != (0)) { l2 = *((s32 *)(AV1_U8P(l0) + (588))); p3 = l2; } l4 = *((s32 *)(AV1_U8P(p3) + (816))); l5 = *((s32 *)(AV1_U8P(l4) + (4))); (AV1_U8P(l4))[9] = ((l5) != 0); return ((l5) != 0); }

/* 0x0016d9f8 (28B) */
void av1_s6lf_0016d9f8_v_o0_uI(void) { *((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(av1_s6lf_sg_00421628_s32_g8) + (20956)))) + (44))) = (s32)(((u32)(*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(av1_s6lf_sg_00421628_s32_g8) + (20956)))) + (44)))) | (u32)(131072))); }

/* 0x0020d430 (8B) */
void av1_s6lf_0020d430_v_o0_uI(s32 a0, s32 a1) { (void)a0; av1_s6lf_sg_0042162c_u8_g8 = a1; }

/* 0x0020de68 (12B) */
void * av1_s6lf_0020de68_p_o0_uI(void) { return av1_s6lf_sg_0042c6c8_u8_a4_g8; }

/* 0x002249d0 (12B) */
f32 av1_s6lf_002249d0_f_o0_uL(f32 f0) { f32 l0; l0 = av1_s6lf_sg_00428184_f32_g8; av1_s6lf_sg_00428184_f32_g8 = f0; return l0; }

/* 0x002249e0 (12B) */
f32 av1_s6lf_002249e0_f_o0_uL(f32 f0) { f32 l0; l0 = av1_s6lf_sg_00428194_f32_g8; av1_s6lf_sg_00428194_f32_g8 = f0; return l0; }

/* 0x00249820 (48B) */
s32 av1_s6lf_00249820_s32_o0_uI(s32 a0, s32 a1, s32 a2) { return ((((u32)(av1_s6lf_sg_00428890_s32_g8) & (u32)(((s32)(1) << (((((a0) + (((((s32)(a1) << 1)) + (a1))))) + (((((s32)(a2) << 3)) + (a2))))))))) != 0); }

/* 0x002506e0 (16B) */
void av1_s6lf_002506e0_v_o0_uI(s32 a0) { av1_s6lf_sg_00428a80_s32_g8 = a0; av1_s6lf_sg_00428a6c_s32_g8 = 1; }

/* 0x0025ac08 (32B) */
void av1_s6lf_0025ac08_v_o0_uI(s32 a0, s32 a1) { *((u16 *)(AV1_U8P(((((s32)(((u32)(a0) & 0xffffU)) << 7)) + (av1_s6lf_sg_00428b10_s32_g8))) + (116))) = ((u32)(*((u16 *)(AV1_U8P(((((s32)(((u32)(a0) & 0xffffU)) << 7)) + (av1_s6lf_sg_00428b10_s32_g8))) + (116)))) | (u32)(a1)); }

/* 0x00298d50 (8B) */
void av1_s6lf_00298d50_v_o0_uI(s32 a0, s32 a1) { (void)a0; av1_s6lf_sg_0042cdcc_s32_g8 = a1; }

/* 0x00298d58 (8B) */
void av1_s6lf_00298d58_v_o0_uI(s32 a0, s32 a1) { (void)a0; av1_s6lf_sg_0042cdd0_s32_g8 = a1; }

/* 0x002cb878 (48B) */
s32 av1_s6lf_002cb878_s32_o0_uI(u8 *a0, u8 *a1, u8 *a2, u8 *a3) { *((s32 *)AV1_U8P(a0)) = av1_s6lf_sg_0042a0ec_s32_g8; *((s32 *)AV1_U8P(a1)) = av1_s6lf_sg_0042a0f0_s32_g8; *((u8 **)(a2)) = AV1_U8P(av1_s6lf_g_003e5e38_u8_a16_g8); *((u8 **)(a3)) = AV1_U8P(av1_s6lf_g_003e6e38_u8_a16_g8); return 0; }

/* 0x0033f718 (12B) */
void av1_s6lf_0033f718_v_o0_uI(f32 f0, f32 f1) { av1_s6lf_sg_0042b90c_f32_g8 = f0; av1_s6lf_sg_0042b910_f32_g8 = f1; }

/* 0x00355ef0 (84B) */
#if defined(__mips__)
void av1_s6lf_00355ef0_cfg_void_NuLF(s32 a0, s32 a1) { u8 * p0; u8 * p1; u8 * p2; u8 * p3; u8 * p4; (void)p1; (void)p3; (void)p4; p3 = AV1_U8P(0xffffU); p4 = AV1_U8P(a1); if ((a1) == (0xffffU)) { p0 = AV1_U8P(4325376); p1 = AV1_U8P(a0); p2 = AV1_U8P(a1); if ((a0) != (0)) { *(u8 **)&(av1_s6lf_sg_0042cf48_s32_g8) = AV1_U8P(av1_s6lf_g_00419de0_u8_a16_g8); *(u8 **)&(av1_s6lf_sg_0042cf50_s32_g8) = AV1_U8P(av1_s6lf_g_00419dc8_u8_a16_g8); *(u8 **)&(av1_s6lf_sg_0042cf58_s32_g8) = AV1_U8P(av1_s6lf_g_00419db0_u8_a16_g8); *(u8 **)&(av1_s6lf_sg_0042cf60_s32_g8) = AV1_U8P(av1_s6lf_g_00419d98_u8_a16_g8); *(u8 **)&(av1_s6lf_sg_0042cf68_s32_g8) = AV1_U8P(av1_s6lf_g_00419d80_u8_a16_g8); p0 = AV1_U8P(av1_s6lf_g_00419de0_u8_a16_g8); p1 = AV1_U8P(av1_s6lf_g_00419db0_u8_a16_g8); p2 = AV1_U8P(av1_s6lf_g_00419d98_u8_a16_g8); } p3 = AV1_U8P(p0); p4 = AV1_U8P(p2); } }
#else
void av1_s6lf_00355ef0_cfg_void_NuLF(s32 a0, s32 a1) { if (a1 == 0xffff && a0 != 0) { av1_s6lf_sg_0042cf48_s32_g8 = (s32)(u64)AV1_U8P(av1_s6lf_g_00419de0_u8_a16_g8); av1_s6lf_sg_0042cf50_s32_g8 = (s32)(u64)AV1_U8P(av1_s6lf_g_00419dc8_u8_a16_g8); av1_s6lf_sg_0042cf58_s32_g8 = (s32)(u64)AV1_U8P(av1_s6lf_g_00419db0_u8_a16_g8); av1_s6lf_sg_0042cf60_s32_g8 = (s32)(u64)AV1_U8P(av1_s6lf_g_00419d98_u8_a16_g8); av1_s6lf_sg_0042cf68_s32_g8 = (s32)(u64)AV1_U8P(av1_s6lf_g_00419d80_u8_a16_g8); } }
#endif

/* 0x00364950 (20B) */
void av1_s6lf_00364950_v_o0_uI(f32 f0, f32 f1) { av1_s6lf_sg_0042c104_f32_g8 = f0; av1_s6lf_sg_0042c100_f32_g8 = f1; av1_s6lf_sg_0042c108_f32_g8 = ((f1) - (f0)); }

