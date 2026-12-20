/* Derived from newlib (mprec.c i2b, from David M. Gay's dtoa), reconstructed from the retail binary.
 * Altered source version. Copyright (C) 1991 by AT&T; dtoa permission notice.
 * SPDX-License-Identifier: LicenseRef-dtoa
 * See THIRD_PARTY_NOTICES.md and LICENSES/LicenseRef-dtoa.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00389fc0(s32, s32);

s32 func_0038A428(s32 a0, s32 a1) {
    s32 b = av1_fn_00389fc0(a0, 1);
    *(s32 *)PS2_PTR(b + 0x14) = a1;
    *(s32 *)PS2_PTR(b + 0x10) = 1;
    return b;
}
