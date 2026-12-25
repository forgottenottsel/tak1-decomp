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

extern const f32 av1_g_0041e308[]; /* halF: 0.5, -0.5 */
extern const f32 av1_g_0041e320[]; /* ln2HI: 6.9313812256e-01 and its negative */
extern const f32 av1_g_0041e328[]; /* ln2LO: 9.0580006145e-06 and its negative */

#define GET_FLOAT_WORD(i, d)                \
    do {                                    \
        union { f32 value; u32 bits; } shape; \
        shape.value = (d);                  \
        (i) = (s32)shape.bits;              \
    } while (0)

#define SET_FLOAT_WORD(d, i)                \
    do {                                    \
        union { f32 value; u32 bits; } shape; \
        shape.bits = (u32)(i);              \
        (d) = shape.value;                  \
    } while (0)

#define halF av1_g_0041e308
#define ln2HI av1_g_0041e320
#define ln2LO av1_g_0041e328

static const f32
one = 1.0f,
huge = 1.0e30f,
twom100 = 7.8886090522e-31f, /* 2**-100 = 0x0d800000 */
o_threshold = 8.8721679688e+01f, /* 0x42b17180 */
u_threshold = -1.0397208405e+02f, /* 0xc2cff1b5 */
invln2 = 1.4426950216e+00f, /* 0x3fb8aa3b */
P1 = 1.6666667163e-01f, /* 0x3e2aaaab */
P2 = -2.7777778450e-03f, /* 0xbb360b61 */
P3 = 6.6137559770e-05f, /* 0x388ab355 */
P4 = -1.6533901999e-06f, /* 0xb5ddea0e */
P5 = 4.1381369442e-08f; /* 0x3331bb4c */

/* __ieee754_expf (fdlibm e_expf.c): e to the power x. */
f32 func_0037E400(f32 x) {
    f32 y, hi, lo, c, t;
    s32 k, xsb;
    u32 hx;

#if !defined(__mips__)
    hi = lo = 0.0f;
    k = 0; /* retail leaves it unset where it cannot matter */
#endif
    GET_FLOAT_WORD(hx, x); /* high word of x */
    xsb = (hx >> 31) & 1; /* sign bit of x */
    hx &= 0x7fffffff; /* high word of |x| */

    /* filter out non-finite argument */
    if (hx >= 0x42b17218) { /* if |x|>=88.721... */
        if (hx > 0x7f800000) return x + x; /* NaN */
        if (hx == 0x7f800000) return (xsb == 0) ? x : 0.0f; /* exp(+-inf)={inf,0} */
        if (x > o_threshold) return huge * huge; /* overflow */
        if (x < u_threshold) return twom100 * twom100; /* underflow */
    }

    /* argument reduction */
    if (hx > 0x3eb17218) { /* if  |x| > 0.5 ln2 */
        if (hx < 0x3F851592) { /* and |x| < 1.5 ln2 */
            hi = x - ln2HI[xsb];
            lo = ln2LO[xsb];
            k = 1 - xsb - xsb;
        } else {
            k = (s32)(invln2 * x + halF[xsb]);
            t = (f32)k;
            hi = x - t * ln2HI[0]; /* t*ln2HI is exact here */
            lo = t * ln2LO[0];
        }
        x = hi - lo;
    } else if (hx < 0x31800000) { /* when |x|<2**-28 */
        if (huge + x > one) return one + x; /* trigger inexact */
    } else {
        k = 0;
    }

    /* x is now in primary range */
    t = x * x;
    c = x - t * (P1 + t * (P2 + t * (P3 + t * (P4 + t * P5))));
    if (k == 0) return one - ((x * c) / (c - 2.0f) - x);
    else y = one - ((lo - (x * c) / (2.0f - c)) - hi);
    if (k >= -125) {
        u32 hy;
        GET_FLOAT_WORD(hy, y);
        SET_FLOAT_WORD(y, hy + (k << 23)); /* add k to y's exponent */
        return y;
    } else {
        u32 hy;
        GET_FLOAT_WORD(hy, y);
        SET_FLOAT_WORD(y, hy + ((k + 100) << 23)); /* add k to y's exponent */
        return y * twom100;
    }
}
