#include "ps2_vu0_mmi.h"

/* Derived from newlib libm kf_tan.c (__kernel_tanf) (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"

typedef union {
    f32 value;
    u32 bits;
} FloatShape;

#define GET_FLOAT_BITS(i, f)  \
    do {                      \
        FloatShape shape;     \
        shape.value = (f);    \
        (i) = (s32)shape.bits; \
    } while (0)
#define SET_FLOAT_BITS(f, i)  \
    do {                      \
        FloatShape shape;     \
        shape.bits = (u32)(i); \
        (f) = shape.value;    \
    } while (0)

extern f32 av1_fn_0037cb20(f32 x); /* fabsf */
extern const f32 av1_g_0041e850[]; /* the 13 polynomial coefficients */

#define T av1_g_0041e850
#define PIO4 7.8539812565e-01f
#define PIO4_LOW 3.7748947079e-08f

/* tan(x + y) for |x| up to pi/4, y being the tail of x; -1/tan when iy is -1. */
f32 func_00380458(f32 x, f32 y, s32 iy) {
    f32 z, r, v, w, s;
    s32 ix, hx;

    GET_FLOAT_BITS(hx, x);
    ix = hx & 0x7fffffff;
    if (ix < 0x31800000) { /* |x| < 2**-28 */
        if ((s32)x == 0) {
            if ((ix | (iy + 1)) == 0) return 1.0f / av1_fn_0037cb20(x);
            return iy == 1 ? x : -1.0f / x;
        }
    }
    if (ix >= 0x3f2ca140) { /* |x| >= 0.6744 */
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        z = PIO4 - x;
        w = PIO4_LOW - y;
        x = z + w;
        y = 0.0f;
    }
    z = x * x;
    w = z * z;
    r = T[1] + w * (T[3] + w * (T[5] + w * (T[7] + w * (T[9] + w * T[11]))));
    v = z * (T[2] + w * (T[4] + w * (T[6] + w * (T[8] + w * (T[10] + w * T[12])))));
    s = z * x;
    r = y + z * (s * (r + v) + y);
    r += T[0] * s;
    w = x + r;
    if (ix >= 0x3f2ca140) {
        v = (f32)iy;
        return (f32)(1 - ((hx >> 30) & 2)) * (v - 2.0f * (x - (w * w / (w + v) - r)));
    }
    if (iy == 1) return w;
    {
        /* -1 / (x + r), computed accurately. */
        f32 a, t;
        s32 i;
        z = w;
        GET_FLOAT_BITS(i, z);
        SET_FLOAT_BITS(z, i & 0xfffff000);
        v = r - (z - x);
        t = a = -1.0f / w;
        GET_FLOAT_BITS(i, t);
        SET_FLOAT_BITS(t, i & 0xfffff000);
        s = 1.0f + t * z;
        return t + a * (s + t * v);
    }
}
