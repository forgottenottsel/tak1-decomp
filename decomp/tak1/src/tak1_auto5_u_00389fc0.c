/* Derived from newlib (mprec.c Balloc, from David M. Gay's dtoa), reconstructed from the retail binary.
 * Altered source version. Copyright (C) 1991 by AT&T; dtoa permission notice.
 * SPDX-License-Identifier: LicenseRef-dtoa
 * See THIRD_PARTY_NOTICES.md and LICENSES/LicenseRef-dtoa.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0038af70(void *, s32, s32);

s32 func_00389FC0(void *a0, s32 a1) {
    s32 rv;
    s32 x;
    if (*(s32 *)((u8 *)a0 + 0x4c) == 0) {
        *(s32 *)((u8 *)a0 + 0x4c) = av1_fn_0038af70(a0, 4, 0x10);
        if (*(s32 *)((u8 *)a0 + 0x4c) == 0) {
            return 0;
        }
    }
    rv = ((s32 *)PS2_PTR(*(s32 *)((u8 *)a0 + 0x4c)))[a1];
    if (rv != 0) {
        ((s32 *)PS2_PTR(*(s32 *)((u8 *)a0 + 0x4c)))[a1] = *(s32 *)PS2_PTR(rv);
    } else {
        x = 1 << a1;
        rv = av1_fn_0038af70(a0, 1, (x - 1) * 4 + 0x18);
        if (rv == 0) {
            return 0;
        }
        *(s32 *)PS2_PTR(rv + 4) = a1;
        *(s32 *)PS2_PTR(rv + 8) = x;
    }
    *(s32 *)PS2_PTR(rv + 0x10) = 0;
    *(s32 *)PS2_PTR(rv + 0xc) = 0;
    return rv;
}
