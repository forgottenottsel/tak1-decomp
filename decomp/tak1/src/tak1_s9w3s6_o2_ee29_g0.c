#include "ps2_types.h"

extern f32 av1_s9w3s6_g_0041e38c;
extern s32 av1_s9w3s6_fn_0038b4b0(s32 a0);
extern s32 av1_s9w3s6_fn_0038e098(u8 *a0, s32 a1, s32 a2, u8 *a3, s32 t0, u8 *t1, s32 t2, u8 *t3, u8 *sp0);
extern s32 av1_s9w3s6_g_003e9728;
extern s32 av1_s9w3s6_g_003e972c;
extern u8 av1_s9w3s6_g_0036e060[];
extern u8 av1_s9w3s6_g_00456e00[];
extern u8 av1_s9w3s6_g_00456e80[];
extern u8 av1_s9w3s6_g_00457300[];
extern u8 av1_s9w3s6_g_004583c0[];
extern void av1_s9w3s6_fn_0038b480(s32 a0);
extern void av1_s9w3s6_fn_0038d900(void *a0, s32 a1);

s32 av1_s9w3s6_0036e0f0(s32 a0, void *a1, s32 a2) {
    s32 ret;
    u8 *s6;

    if (av1_s9w3s6_fn_0038b4b0(av1_s9w3s6_g_003e972c) < 0) {
        return -200;
    }
    s6 = av1_s9w3s6_g_00456e00;
    if (*(s32 *)(s6 + 0x24) == 0) {
        av1_s9w3s6_fn_0038b480(av1_s9w3s6_g_003e972c);
        return -100;
    }

    *(s32 *)(av1_s9w3s6_g_00456e80 + 0x0) = a0;
    *(u8 **)(av1_s9w3s6_g_00456e80 + 0x1c) = av1_s9w3s6_g_00457300;
    *(void **)(av1_s9w3s6_g_00456e80 + 0x18) = a1;
    *(s32 *)(av1_s9w3s6_g_00456e80 + 0xc) = a2;

    av1_s9w3s6_fn_0038d900(a1, a2);
    av1_s9w3s6_fn_0038d900(av1_s9w3s6_g_00457300, 0xc0);
    ret = av1_s9w3s6_fn_0038e098(s6, 5, 1, av1_s9w3s6_g_00456e80, 0x30, av1_s9w3s6_g_004583c0, 4, av1_s9w3s6_g_0036e060, av1_s9w3s6_g_00457300);
    if (ret == 0) {
        av1_s9w3s6_g_003e9728 = 5;
    } else {
        av1_s9w3s6_fn_0038b480(av1_s9w3s6_g_003e972c);
    }
    return ret;
}
#define GET_FLOAT_WORD(i, d)        \
    do {                            \
        union {                     \
            f32 value;              \
            s32 wval;               \
        } gf_u;                     \
        gf_u.value = (d);           \
        (i) = gf_u.wval;            \
    } while (0)

#define SET_FLOAT_WORD(d, i)        \
    do {                            \
        union {                     \
            f32 value;              \
            s32 wval;               \
        } sf_u;                     \
        sf_u.wval = (i);            \
        (d) = sf_u.value;           \
    } while (0)

f32 av1_s9w3s6_0037e908(f32 x) {
    const f32 ln2_hi = 0.693138123f;
    const f32 ln2_lo = 9.05800061e-06f;
    const f32 two25 = 33554432.0f;
    const f32 Lg1 = 0.666666687f;
    const f32 Lg2 = 0.400000006f;
    const f32 Lg3 = 0.285714298f;
    const f32 Lg4 = 0.222221985f;
    const f32 Lg5 = 0.181835726f;
    const f32 Lg6 = 0.153138384f;
    const f32 Lg7 = 0.147981986f;
    const f32 zero = 0.0f;
    f32 hfsq;
    f32 f;
    f32 s;
    f32 z;
    f32 R;
    f32 w;
    f32 t1;
    f32 t2;
    f32 dk;
    s32 k;
    s32 ix;
    s32 i;
    s32 j;

    GET_FLOAT_WORD(ix, x);
    k = 0;
    if (ix < 0x00800000) {
        if ((ix & 0x7fffffff) == 0) {
            return av1_s9w3s6_g_0041e38c;
        }
        k -= 25;
        if (ix < 0) {
            return (x - x) / zero;
        }
        x *= two25;
        GET_FLOAT_WORD(ix, x);
    }
    if (ix >= 0x7f800000) {
        return x + x;
    }
    k += (ix >> 23) - 127;
    ix &= 0x007fffff;
    i = (ix + 0x004afb20) & 0x00800000;
    SET_FLOAT_WORD(x, ix | (i ^ 0x3f800000));
    k += (i >> 23);
    f = x - 1.0f;
    if ((0x007fffff & (15 + ix)) < 16) {
        if (f == zero) {
            if (k == 0) {
                return zero;
            }
            dk = (f32)k;
            return dk * ln2_hi + dk * ln2_lo;
        }
        R = f * f * (0.5f - 0.333333343f * f);
        if (k == 0) {
            return f - R;
        }
        dk = (f32)k;
        return dk * ln2_hi - ((R - dk * ln2_lo) - f);
    }
    s = f / (2.0f + f);
    dk = (f32)k;
    z = s * s;
    i = ix - 0x30a3d0;
    w = z * z;
    j = 0x35c288 - ix;
    t1 = w * (Lg2 + w * (Lg4 + w * Lg6));
    t2 = z * (Lg1 + w * (Lg3 + w * (Lg5 + w * Lg7)));
    R = t2 + t1;
    if ((i |= j) > 0) {
        hfsq = 0.5f * f * f;
        if (k == 0) {
            return f - (hfsq - s * (hfsq + R));
        }
        return dk * ln2_hi - ((hfsq - (s * (hfsq + R) + dk * ln2_lo)) - f);
    }
    if (k == 0) {
        return f - s * (f - R);
    }
    return dk * ln2_hi - ((s * (f - R) - dk * ln2_lo) - f);
}
