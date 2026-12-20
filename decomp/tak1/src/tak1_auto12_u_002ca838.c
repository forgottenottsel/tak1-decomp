/* Derived from zlib (inflateReset), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002c8df0(void *arg0, u8 *arg1, s32 *arg2);

s32 func_002CA838(u8 *z) {
    u8 *s;

    if (z == 0 || (s = (u8 *)PS2_PTR(*(u32 *)(z + 0x1c))) == 0) {
        return -2;
    }
    *(u32 *)(z + 0x08) = *(u32 *)(z + 0x14) = 0;
    *(u32 *)(z + 0x18) = 0;
    *(s32 *)(s + 0x00) = *(s32 *)(s + 0x0c) ? 7 : 0;
    av1_fn_002c8df0(PS2_PTR(*(u32 *)((u8 *)PS2_PTR(*(u32 *)(z + 0x1c)) + 0x14)), z, 0);
    return 0;
}
