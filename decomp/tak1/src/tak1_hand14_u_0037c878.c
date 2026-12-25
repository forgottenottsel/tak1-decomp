/* Derived from newlib libm (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

extern const f32 av1_g_0041e208[]; /* atanhi: atan of 0.5, 1, 1.5 and inf */
extern const f32 av1_g_0041e218[]; /* atanlo: their tails */
extern const f32 av1_g_0041e228[]; /* aT */
extern f32 av1_fn_0037cb20(f32 x); /* fabsf */

#define GET_FLOAT_WORD(i, d)                \
    do {                                    \
        union { f32 value; u32 bits; } shape; \
        shape.value = (d);                  \
        (i) = (s32)shape.bits;              \
    } while (0)

#define atanhi av1_g_0041e208
#define atanlo av1_g_0041e218
#define aT av1_g_0041e228

static const f32
one = 1.0f,
huge = 1.0e30f;

/* atanf (fdlibm s_atanf.c). */
f32 func_0037C878(f32 x) {
    f32 w, s1, s2, z;
    s32 ix, hx, id;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7fffffff;
    if (ix >= 0x50800000) { /* if |x| >= 2^34 */
        if (ix > 0x7f800000) return x + x; /* NaN */
        if (hx > 0) return atanhi[3] + atanlo[3];
        else return -atanhi[3] - atanlo[3];
    }
    if (ix < 0x3ee00000) { /* |x| < 0.4375 */
        if (ix < 0x31000000) { /* |x| < 2^-29 */
            if (huge + x > one) return x; /* raise inexact */
        }
        id = -1;
    } else {
        x = av1_fn_0037cb20(x);
        if (ix < 0x3f980000) { /* |x| < 1.1875 */
            if (ix < 0x3f300000) { /* 7/16 <=|x|<11/16 */
                id = 0;
                x = (2.0f * x - one) / (2.0f + x);
            } else { /* 11/16<=|x|< 19/16 */
                id = 1;
                x = (x - one) / (x + one);
            }
        } else {
            if (ix < 0x401c0000) { /* |x| < 2.4375 */
                id = 2;
                x = (x - 1.5f) / (one + 1.5f * x);
            } else { /* 2.4375 <= |x| < 2^66 */
                id = 3;
                x = -1.0f / x;
            }
        }
    }
    /* end of argument reduction */
    z = x * x;
    w = z * z;
    /* break sum from i=0 to 10 aT[i]z**(i+1) into odd and even poly */
    s1 = z * (aT[0] + w * (aT[2] + w * (aT[4] + w * (aT[6] + w * (aT[8] + w * aT[10])))));
    s2 = w * (aT[1] + w * (aT[3] + w * (aT[5] + w * (aT[7] + w * aT[9]))));
    if (id < 0) return x - x * (s1 + s2);
    else {
        z = atanhi[id] - ((x * (s1 + s2) - atanlo[id]) - x);
        return (hx < 0) ? -z : z;
    }
}
