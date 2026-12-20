/* Derived from newlib libm (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
typedef union { f32 value; u32 bits; } fshape_t;
#define GETW(i, d) do { fshape_t gf_u; gf_u.value = (d); (i) = gf_u.bits; } while (0)
extern s32 av1_fn_0037f5f0(f32 x, f32 *y);
extern f32 av1_fn_00380458(f32 x, f32 y, s32 iy);
f32 func_0037CB40(f32 x)
{
    f32 y[2], z = 0.0f;
    s32 n, ix;
    GETW(ix, x);
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fda) {
        return av1_fn_00380458(x, z, 1);
    } else if (ix >= 0x7f800000) {
        return x - x;
    } else {
        n = av1_fn_0037f5f0(x, y);
        return av1_fn_00380458(y[0], y[1], 1 - ((n & 1) << 1));
    }
}
