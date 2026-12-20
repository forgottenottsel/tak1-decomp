#include "ps2_types.h"

extern f32 av1_s9w3s1_fn_0037e908(f32 x);
extern f32 av1_s9w3s1_g_0041e3a4;
extern u32 av1_s9w3s1_fn_00373e48(void *a0, s32 a1);
extern u8 av1_s9w3s1_g_0041d880[];
extern u8 av1_s9w3s1_g_0041d8a8[];
extern void av1_s9w3s1_fn_00370208(void *ctx, const void *msg);
extern void av1_s9w3s1_fn_00372778(u32 a0);

void av1_s9w3s1_00370808(u8 *arg0) {
    u32 code;
    u32 chroma;
    u32 prof;
    u32 vbv_hi;
    u32 f1;
    u32 f2;
    u32 f3;

    *(s32 *)(arg0 + 0x848) = 1;
    av1_s9w3s1_fn_00372778(0U);
    code = av1_s9w3s1_fn_00373e48(arg0, 0x1c);
    f3 = (code >> 1) & 0xfff;
    f2 = (code >> 0xd) & 3;
    f1 = (code >> 0xf) & 3;
    chroma = (code >> 0x11) & 3;
    *(u32 *)(arg0 + 0x140) = chroma;
    if (chroma != 1) {
        av1_s9w3s1_fn_00370208(arg0, av1_s9w3s1_g_0041d880);
    }
    *(u32 *)(arg0 + 0x13c) = (code >> 0x13) & 1;
    prof = code >> 0x14;
    vbv_hi = av1_s9w3s1_fn_00373e48(arg0, 0x10) >> 8;
    if (prof != 0x48 && prof != 0x58 && prof != 0x44) {
        av1_s9w3s1_fn_00370208(arg0, av1_s9w3s1_g_0041d8a8);
    }
    *(u32 *)(arg0 + 0x124) = (f1 << 0xc) | (*(u32 *)(arg0 + 0x124) & 0xfff);
    *(u32 *)(arg0 + 0x128) = (f2 << 0xc) | (*(u32 *)(arg0 + 0x128) & 0xfff);
    *(u32 *)(arg0 + 0x134) += f3 << 0x12;
    *(u32 *)(arg0 + 0x138) += vbv_hi << 0xa;
}
#define GET_FLOAT_WORD(i, d) do { union { f32 f; s32 w; } gf_u; gf_u.f = (d); (i) = gf_u.w; } while (0)
#define SET_FLOAT_WORD(d, i) do { union { f32 f; s32 w; } sf_u; sf_u.w = (i); (d) = sf_u.f; } while (0)

f32 av1_s9w3s1_0037ec30(f32 x) {
    f32 y;
    f32 z;
    s32 i;
    s32 k;
    s32 hx;

    GET_FLOAT_WORD(hx, x);
    k = 0;
    if (hx < 0x00800000) {
        if ((hx & 0x7fffffff) == 0) {
            return av1_s9w3s1_g_0041e3a4;
        }
        k = -25;
        if (hx < 0) {
            return (x - x) / 0.0f;
        }
        x *= 33554432.0f;
        GET_FLOAT_WORD(hx, x);
    }
    if (hx >= 0x7f800000) {
        return x + x;
    }
    k += (hx >> 23) - 127;
    i = (s32)(((u32)k & 0x80000000U) >> 31);
    hx = (hx & 0x007fffff) | ((0x7f - i) << 23);
    y = (f32)(k + i);
    SET_FLOAT_WORD(x, hx);
    z = y * 7.903415e-07f + av1_s9w3s1_fn_0037e908(x) * 0.4342945f;
    return z + y * 0.3010292f;
}
