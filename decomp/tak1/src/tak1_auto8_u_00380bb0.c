/* Derived from newlib libm (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
typedef union { f32 value; u32 bits; } fshape_t;
#define GETW(i, d) do { fshape_t gf_u; gf_u.value = (d); (i) = gf_u.bits; } while (0)
#define SETW(d, i) do { fshape_t sf_u; sf_u.bits = (i); (d) = sf_u.value; } while (0)
f32 func_00380BB0(f32 x, f32 y)
{
    u32 ix, iy;
    GETW(ix, x);
    GETW(iy, y);
    SETW(x, (ix & 0x7fffffff) | (iy & 0x80000000));
    return x;
}
