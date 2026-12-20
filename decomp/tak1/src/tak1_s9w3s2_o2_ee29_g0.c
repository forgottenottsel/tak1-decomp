#include "ps2_types.h"

extern f32 av1_s9w3s2_fn_0037c878(f32 f12);
extern f32 av1_s9w3s2_fn_0037cb20(f32 f12);
extern f32 av1_s9w3s2_g_0041e2f8;
extern s32 av1_s9w3s2_fn_0038b4b0(s32 a0);
extern s32 av1_s9w3s2_fn_0038e098(u8 *a0, s32 a1, s32 a2, u8 *a3, s32 a4, u8 *a5, s32 a6, u8 *a7, s32 a8);
extern s32 av1_s9w3s2_g_003e9728;
extern s32 av1_s9w3s2_g_003e972c;
extern u8 *av1_s9w3s2_fn_00381908(u8 *a0, const char *a1, s32 a2);
extern u8 av1_s9w3s2_g_0036e6c8[];
extern u8 av1_s9w3s2_g_00456e00[];
extern u8 av1_s9w3s2_g_00456eb0[];
extern u8 av1_s9w3s2_g_004573c0[];
extern u8 av1_s9w3s2_g_004583c0[];
extern void av1_s9w3s2_fn_0038b480(s32 a0);
extern void av1_s9w3s2_fn_0038d900(u8 *a0, s32 a1);

s32 av1_s9w3s2_0036de30(s32 arg0, s32 arg1, const char *arg2, s32 arg3) {
    s32 ret;
    u8 *p;

    if (av1_s9w3s2_fn_0038b4b0(av1_s9w3s2_g_003e972c) < 0) {
        return -200;
    }
    p = av1_s9w3s2_g_00456e00;
    if (*(s32 *)(p + 0x24) == 0) {
        av1_s9w3s2_fn_0038b480(av1_s9w3s2_g_003e972c);
        return -100;
    }
    if (arg2 == 0 || *arg2 == '\0') {
        av1_s9w3s2_fn_0038b480(av1_s9w3s2_g_003e972c);
        return -210;
    }
    av1_s9w3s2_fn_00381908(av1_s9w3s2_g_00456eb0 + 0x14, arg2, 0x3FF);
    *(s32 *)(av1_s9w3s2_g_00456eb0 + 0) = arg0;
    *(s32 *)(av1_s9w3s2_g_00456eb0 + 8) = arg3;
    *(s32 *)(av1_s9w3s2_g_00456eb0 + 4) = arg1;
    *(u8 *)(av1_s9w3s2_g_00456eb0 + 0x413) = 0;
    ret = av1_s9w3s2_fn_0038e098(p, 2, 1, av1_s9w3s2_g_00456eb0, 0x414, av1_s9w3s2_g_004583c0, 4, 0, 0);
    if (ret == 0) {
        av1_s9w3s2_g_003e9728 = 2;
    } else {
        av1_s9w3s2_fn_0038b480(av1_s9w3s2_g_003e972c);
    }
    return ret;
}
s32 av1_s9w3s2_0036e750(s32 arg0, s32 arg1, const char *arg2, s32 arg3) {
    s32 ret;
    u8 *p;

    if (av1_s9w3s2_fn_0038b4b0(av1_s9w3s2_g_003e972c) < 0) {
        return -200;
    }
    p = av1_s9w3s2_g_00456e00;
    if (*(s32 *)(p + 0x24) == 0) {
        av1_s9w3s2_fn_0038b480(av1_s9w3s2_g_003e972c);
        return -100;
    }
    if (arg2 == 0 || *arg2 == '\0') {
        av1_s9w3s2_fn_0038b480(av1_s9w3s2_g_003e972c);
        return -210;
    }
    *(s32 *)(av1_s9w3s2_g_00456eb0 + 0) = arg0;
    *(u8 **)(av1_s9w3s2_g_00456eb0 + 0x10) = av1_s9w3s2_g_004573c0;
    *(s32 *)(av1_s9w3s2_g_00456eb0 + 4) = arg1;
    av1_s9w3s2_fn_00381908(av1_s9w3s2_g_00456eb0 + 0x14, arg2, 0x3FF);
    *(u8 *)(av1_s9w3s2_g_00456eb0 + 0x413) = 0;
    av1_s9w3s2_fn_0038d900(av1_s9w3s2_g_004573c0, 0x400);
    ret = av1_s9w3s2_fn_0038e098(p, 0xC, 1, av1_s9w3s2_g_00456eb0, 0x414, av1_s9w3s2_g_004583c0, 4, av1_s9w3s2_g_0036e6c8, arg3);
    if (ret == 0) {
        av1_s9w3s2_g_003e9728 = 0xC;
    } else {
        av1_s9w3s2_fn_0038b480(av1_s9w3s2_g_003e972c);
    }
    return ret;
}
#define GET_FLOAT_WORD(i, d) do { union { f32 f; s32 v; } gf_u; gf_u.f = (d); (i) = gf_u.v; } while (0)
#define SET_FLOAT_WORD(d, i) do { union { f32 f; s32 v; } sf_u; sf_u.v = (i); (d) = sf_u.f; } while (0)

f32 av1_s9w3s2_0037e118(f32 y, f32 x) {
    f32 z;
    s32 k, m, hx, hy, ix, iy;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7FFFFFFF;
    GET_FLOAT_WORD(hy, y);
    iy = hy & 0x7FFFFFFF;

    if ((ix > 0x7F800000) || (iy > 0x7F800000)) {
        return x + y;
    }
    if (hx == 0x3F800000) {
        return av1_s9w3s2_fn_0037c878(y);
    }
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);

    if (iy == 0) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return 3.1415925f;
        case 3:
            return -3.1415925f;
        }
    }
    if (ix == 0) {
        return (hy < 0) ? -1.5707964f : 1.5707964f;
    }
    if (ix == 0x7F800000) {
        if (iy == 0x7F800000) {
            switch (m) {
            case 0:
                return 0.7853982f;
            case 1:
                return -0.7853982f;
            case 2:
                return 2.3561945f;
            case 3:
                return -2.3561945f;
            }
        } else {
            switch (m) {
            case 0:
                return 0.0f;
            case 1:
                return av1_s9w3s2_g_0041e2f8;
            case 2:
                return 3.1415925f;
            case 3:
                return -3.1415925f;
            }
        }
    }
    if (iy == 0x7F800000) {
        return (hy < 0) ? -1.5707964f : 1.5707964f;
    }

    k = (iy - ix) >> 23;
    if (k > 60) {
        z = 1.5707965f;
    } else if (hx < 0 && k < -60) {
        z = 0.0f;
    } else {
        z = av1_s9w3s2_fn_0037c878(av1_s9w3s2_fn_0037cb20(y / x));
    }
    switch (m) {
    case 0:
        return z;
    case 1:
        {
            u32 zh;
            GET_FLOAT_WORD(zh, z);
            SET_FLOAT_WORD(z, zh ^ 0x80000000U);
        }
        return z;
    case 2:
        return 3.1415925f - (z - 1.5099579e-7f);
    default:
        return (z - 1.5099579e-7f) - 3.1415925f;
    }
}
