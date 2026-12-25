#include "ps2_vu0_mmi.h"

/* Derived from newlib libm e_log.c (__ieee754_log) (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"

typedef union {
    f64 value;
    struct {
        u32 low;
        u32 high;
    } parts;
} DoubleShape;

#define EXTRACT_WORDS(hi, lo, d)       \
    do {                               \
        DoubleShape shape;             \
        shape.value = (d);             \
        (hi) = (s32)shape.parts.high;  \
        (lo) = shape.parts.low;   \
    } while (0)
#define GET_HIGH_WORD(i, d)            \
    do {                               \
        DoubleShape shape;             \
        shape.value = (d);             \
        (i) = (s32)shape.parts.high;   \
    } while (0)
#define SET_HIGH_WORD(d, v)            \
    do {                               \
        DoubleShape shape;             \
        shape.value = (d);             \
        shape.parts.high = (u32)(v);   \
        (d) = shape.value;             \
    } while (0)

/* The FPU is single precision only: double arithmetic is done by library calls. */
#define ADD av1_fn_00213de8
extern f64 ADD(f64 a, f64 b); /* a + b */
#define SUB av1_fn_00213e40
extern f64 SUB(f64 a, f64 b); /* a - b */
#define MUL av1_fn_00213ea8
extern f64 MUL(f64 a, f64 b); /* a * b */
#define DIV av1_fn_00214150
extern f64 DIV(f64 a, f64 b); /* a / b */
#define COMPARE av1_fn_002143d0
extern s32 COMPARE(f64 a, f64 b); /* negative, 0 or positive as a < b, a == b or a > b */
#define FROM_INT av1_fn_00214420
extern f64 FROM_INT(s32 i);

extern const f64 av1_g_0041efb0; /* -infinity */

#define LN2_HI 6.93147180369123816490e-01
#define LN2_LO 1.90821492927058770002e-10
#define TWO54 1.80143985094819840000e+16
#define LG1 6.666666666666735130e-01
#define LG2 3.999999999940941908e-01
#define LG3 2.857142874366239149e-01
#define LG4 2.222219843214978396e-01
#define LG5 1.818357216161805012e-01
#define LG6 1.531383769920937332e-01
#define LG7 1.479819860511658591e-01

/* Natural logarithm: x = 2**k * (1 + f), and log(1 + f) comes from a polynomial in s = f / (2 + f). */
f64 func_00386F98(f64 x) {
    f64 hfsq, f, s, z, R, w, t1, t2, dk;
    s32 k, hx, i, j;
    u32 lx;

    EXTRACT_WORDS(hx, lx, x);
    k = 0;
    if (hx < 0x00100000) { /* x < 2**-1022 */
        if (((hx & 0x7fffffff) | lx) == 0) return av1_g_0041efb0;
        if (hx < 0) return 0.0; /* the logarithm of a negative number: no NaN in this build */
        k -= 54;
        x = MUL(x, TWO54);
        GET_HIGH_WORD(hx, x);
    }
    if (hx >= 0x7ff00000) return ADD(x, x);
    k += (hx >> 20) - 1023;
    hx &= 0x000fffff;
    i = (hx + 0x95f64) & 0x100000;
    SET_HIGH_WORD(x, hx | (i ^ 0x3ff00000));
    k += i >> 20;
    f = SUB(x, 1.0);
    if ((0x000fffff & (2 + hx)) < 3) { /* |f| < 2**-20 */
        if (COMPARE(f, 0.0) == 0) {
            if (k == 0) return 0.0;
            dk = FROM_INT(k);
            return ADD(MUL(dk, LN2_HI), MUL(dk, LN2_LO));
        }
        R = MUL(MUL(f, f), SUB(0.5, MUL(f, 0.33333333333333333)));
        if (k == 0) return SUB(f, R);
        dk = FROM_INT(k);
        return SUB(MUL(dk, LN2_HI), SUB(SUB(R, MUL(dk, LN2_LO)), f));
    }
    s = DIV(f, ADD(f, 2.0));
    dk = FROM_INT(k);
    z = MUL(s, s);
    i = hx - 0x6147a;
    w = MUL(z, z);
    j = 0x6b851 - hx;
    t1 = MUL(w, ADD(MUL(w, ADD(MUL(w, LG6), LG4)), LG2));
    t2 = MUL(z, ADD(MUL(w, ADD(MUL(w, ADD(MUL(w, LG7), LG5)), LG3)), LG1));
    i |= j;
    R = ADD(t2, t1);
    if (i > 0) {
        hfsq = MUL(f, MUL(f, 0.5));
        if (k == 0) return SUB(f, SUB(hfsq, MUL(s, ADD(hfsq, R))));
        return SUB(MUL(dk, LN2_HI), SUB(SUB(hfsq, ADD(MUL(s, ADD(hfsq, R)), MUL(dk, LN2_LO))), f));
    }
    if (k == 0) return SUB(f, MUL(s, SUB(f, R)));
    return SUB(MUL(dk, LN2_HI), SUB(SUB(MUL(s, SUB(f, R)), MUL(dk, LN2_LO)), f));
}
