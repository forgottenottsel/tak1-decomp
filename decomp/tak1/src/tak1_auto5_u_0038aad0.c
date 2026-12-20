/* Derived from newlib (mprec.c ulp, from David M. Gay's dtoa), reconstructed from the retail binary.
 * Altered source version. Copyright (C) 1991 by AT&T; dtoa permission notice.
 * SPDX-License-Identifier: LicenseRef-dtoa
 * See THIRD_PARTY_NOTICES.md and LICENSES/LicenseRef-dtoa.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union DblU_0038AAD0 {
    double d;
    u32 i[2];
} DblU_0038AAD0;

double func_0038AAD0(double _x) {
    DblU_0038AAD0 x;
    DblU_0038AAD0 a;
    s32 L;
    x.d = _x;
    L = (x.i[1] & 0x7ff00000) - (53 - 1) * 0x100000;
    if (L > 0) {
        a.i[1] = L;
        a.i[0] = 0;
    } else {
        L = -L >> 20;
        if (L < 20) {
            a.i[1] = 0x80000 >> L;
            a.i[0] = 0;
        } else {
            a.i[1] = 0;
            L -= 20;
            a.i[0] = L >= 31 ? 1 : 1 << (31 - L);
        }
    }
    return a.d;
}
