#include "ps2_types.h"

/* Byte-matched Avalanche v1 (Tak 1, SLUS-20519) leaf integer, float, and vector math helpers. */

s32 av1_math_00114a30(const u8 *p0) {return *(const s32 *)(((p0 + (294912))) + (7284));}
f32 av1_fmath_0011d618(f32 f0) {return (f0 * 512.0f);}
f32 av1_fmath_0011d628(f32 f0) {return (f0 * 448.0f);}
void av1_inc_wrap_10246_54_00130eb0(s32 *p) { s32 v = p[10246] + 1; p[10246] = v; if (v >= 54) { p[10246] = 0; } }
s32 av1_math_00151de8(const u8 *p0, const u8 *p1) {return (*(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (0))) + (0)) - *(const s32 *)((*(const u8 *const *)((const u8 *)p1 + (0))) + (0)));}
s32 av1_math_001d6488(const u8 *p0) {return ((*(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (156))) + (896)) != 0) ? ((*(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (156))) + (896)) + (496))) : 0);}
s32 av1_math_001d8668(const u8 *p0) {return ((*(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (156))) + (896)) != 0) ? ((*(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (156))) + (896)) + (496))) : 0);}
s32 av1_math_0020df38(const u8 *p0, s32 a1) {return *(const s32 *)(((p0 + (((a1) * (12))))) + (24));}
s32 av1_math_00210798(const s32 *p0, s32 a1, s32 a2) {return (p0[1] + (((a2 + (((a1) * (p0[3]))))) * (40)));}
f32 av1_fmath_0026d020(f32 *p0, f32 f0, f32 f1, f32 f2) {
    p0[175] = f2;
    p0[174] = (f1 * f1);
    p0[173] = ((1.0f / (f0 - f1)) * (1.0f / (f0 - f1)));
    return ((1.0f / (f0 - f1)) * (1.0f / (f0 - f1)));
}
s32 av1_math_002841a0(const s32 *p0, s32 a1, s32 a2) {return (p0[37] + (((a1 + (((a2) * (p0[38]))))) * (240)));}
s32 av1_math_002850a8(const s32 *p0, s32 a1, s32 a2) {return (p0[1] + ((s32)((a2 + (((a1) * (p0[3]))))) << 1));}
s32 av1_math_002bdf00(const s32 *p0, s32 a1) {return (p0[10] + ((s32)(a1) << 2));}
s32 av1_math_002c14e0(s32 a0) {return (s32)(((u32)(((u32)(((u32)(a0) & 0x1c03U)) | (u32)(((s32)(((u32)(a0) & 0xccU)) << 2)))) | (u32)(((u32)(((u32)(a0) & 0x330U)) >> 2))));}
s32 av1_math_002c18a8(const s16 *p0, s32 a1) {return ((s32)(((s32)(((((-32769) < (((((32767) < (((s32)(((((s32)(((s32)(a1) << 16)) >> 16)) * (p0[3]))) >> 8))) != 0) ? (32767) : (((s32)(((((s32)(((s32)(a1) << 16)) >> 16)) * (p0[3]))) >> 8))))) == 0) ? (-32768) : (((((32767) < (((s32)(((((s32)(((s32)(a1) << 16)) >> 16)) * (p0[3]))) >> 8))) != 0) ? (32767) : (((s32)(((((s32)(((s32)(a1) << 16)) >> 16)) * (p0[3]))) >> 8)))))) << 16)) >> 16);}
f32 av1_fmath_002c2a48(f32 f0) {return (f0 * f0);}
s32 av1_math_002c2ce8(const u8 *p0, s32 a1) {return (*(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (4))) + (4)) + ((a1) * (28)));}
f32 av1_fmath_002d1bd0(f32 f0, f32 f1, f32 f2, f32 f3) {return ((f0 + (f1 * f3)) + (((f2 * f3) * f3) * 0.5f));}
s32 av1_math_002d27d8(const s32 *p0) {return (s32)(((u32)(((s32)(p0[3]) >> 1)) & 0x1U));}
s32 av1_math_002eff48(const s32 *p0, s32 a1) {return (p0[112] + ((s32)(a1) << 4));}
s32 av1_math_002fec18(const s32 *p0, s32 a1, s32 a2) {return (p0[1] + (((a2 + (((a1) * (p0[3]))))) * (12)));}
s32 av1_math_0033b8d0(const u8 *p0) {return *(const s32 *)(((p0 + (0x8000))) + (13112));}
s32 av1_math_0033c418(const u8 *p0) {return *(const s32 *)(((p0 + (0x8000))) + (12960));}
s32 av1_math_00348378(const u8 *p0) {return *(const s32 *)(((p0 + (0x8000))) + (13116));}
s32 av1_math_0034d380(const u8 *p0, s32 a1) {return *(const s32 *)(((p0 + (((s32)(a1) << 2)))) + (16));}
s32 av1_math_00353aa0(const s32 *p0) {return ((0) < (p0[6]));}
s32 av1_math_00366010(const u8 *p0, const u8 *p1) {return (*(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (0))) + (0)) - *(const s32 *)((*(const u8 *const *)((const u8 *)p1 + (0))) + (0)));}
s32 av1_math_003664b0(const s32 *p0, s32 a1, s32 a2) {return (a1 + (((a2) * (p0[6]))));}
s32 av1_math_00369eb8(const s32 *p0) {return (s32)(((u32)(((p0[21]) < (p0[18]))) ^ 0x1U));}
f32 av1_fmath_00377a18(const f32 *p0, const f32 *p1) {return (((p0[0] * p1[0]) + (p0[1] * p1[1])) + (p0[2] * p1[2]));}
