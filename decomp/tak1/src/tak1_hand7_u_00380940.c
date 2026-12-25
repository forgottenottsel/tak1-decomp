/* Derived from newlib libm (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* floorf: rounds down to a whole number. */
typedef union { f32 f; s32 i; } FloatBits;
#define GET_WORD(w, v) do { FloatBits u_; u_.f = (v); (w) = u_.i; } while (0)
#define SET_WORD(v, w) do { FloatBits u_; u_.i = (w); (v) = u_.f; } while (0)

f32 func_00380940(f32 x) {
    s32 i0;
    s32 j0;
    u32 i;

    GET_WORD(i0, x);
    j0 = ((i0 >> 23) & 0xff) - 0x7f;
    if (j0 < 23) {
        if (j0 < 0) {
            if (1.0e30f + x > 0.0f) {
                if (i0 >= 0) i0 = 0;
                else if ((i0 & 0x7fffffff) != 0) i0 = (s32)0xbf800000U;
            }
        } else {
            i = 0x007fffff >> j0;
            if ((i0 & i) == 0) return x;
            if (1.0e30f + x > 0.0f) {
                if (i0 < 0) i0 += 0x00800000 >> j0;
                i0 &= ~i;
            }
        }
    } else {
        if (j0 == 0x80) return x + x;
        return x;
    }
    SET_WORD(x, i0);
    return x;
}
