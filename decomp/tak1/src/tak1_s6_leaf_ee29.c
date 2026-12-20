/* Sprint 6 leaf functions (main/tak1_s6_leaf_ee29) */
#include "ps2_types.h"

#if defined(__mips__)
#define AV1_U8P(x) ((u8 *)(x))
#else
#define AV1_U8P(x) ((u8 *)(u64)(x))
#endif

/* 0x001dc460 (36B) */
void av1_s6lf_001dc460_v_o0_uI(u8 *a0) { *((f32 *)(AV1_U8P(a0) + (236))) = ((*((f32 *)(AV1_U8P(*((s32 *)AV1_U8P(a0))) + (800)))) / (*((f32 *)(AV1_U8P(*((s32 *)(AV1_U8P(a0) + (156)))) + (768))))); }

/* 0x00267da8 (68B) */
s32 av1_s6lf_00267da8_cfg_s32_NuLF(s32 a0, u8 *a1, f32 f0, f32 f1) { f32 l0; (void)a0; if ((a1) == (0)) { return 0; } l0 = *((f32 *)(AV1_U8P(a1) + (316))); if ((l0) != (f0)) { *((f32 *)(AV1_U8P(a1) + (324))) = f0; *((f32 *)(AV1_U8P(a1) + (320))) = ((((f0) - (l0))) / (f1)); return 1; } return 1; }

/* 0x002b3808 (92B) */
void av1_s6lf_002b3808_v_o3_uI(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) { *((f32 *)AV1_U8P(a0)) = ((f0) / (f4)); *((f32 *)(AV1_U8P(a0) + (4))) = ((f1) / (f5)); *((f32 *)(AV1_U8P(a0) + (8))) = ((((f0) + (f2))) / (f4)); *((f32 *)(AV1_U8P(a0) + (12))) = ((f1) / (f5)); *((f32 *)(AV1_U8P(a0) + (16))) = ((((f0) + (f2))) / (f4)); *((f32 *)(AV1_U8P(a0) + (20))) = ((((f1) + (f3))) / (f5)); *((f32 *)(AV1_U8P(a0) + (24))) = ((f0) / (f4)); *((f32 *)(AV1_U8P(a0) + (28))) = ((((f1) + (f3))) / (f5)); }

