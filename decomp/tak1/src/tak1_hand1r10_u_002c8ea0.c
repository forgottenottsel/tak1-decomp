/* Derived from zlib (inflate_blocks_new), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002c8df0(void *arg0, u8 *arg1, s32 *arg2);

#define ZALLOC(z, n, sz) PS2_CALLFN(u32, (u32, u32, u32), *(u32 *)((z) + 0x20))(*(u32 *)((z) + 0x28), (n), (sz))
#define ZFREE(z, p) PS2_CALLFN(void, (u32, u32), *(u32 *)((z) + 0x24))(*(u32 *)((z) + 0x28), (p))

u32 func_002C8EA0(u8 *z, u32 c, u32 w) {
    u8 *s;

    if ((s = (u8 *)PS2_PTR(ZALLOC(z, 1, 0x40))) == 0) {
        return 0;
    }
    if ((*(u32 *)(s + 0x24) = ZALLOC(z, 8, 1440)) == 0) {
        ZFREE(z, PS2_ADDR(s));
        return 0;
    }
    if ((*(u32 *)(s + 0x28) = ZALLOC(z, 1, w)) == 0) {
        ZFREE(z, *(u32 *)(s + 0x24));
        ZFREE(z, PS2_ADDR(s));
        return 0;
    }
    *(u32 *)(s + 0x2c) = *(u32 *)(s + 0x28) + w;
    *(u32 *)(s + 0x38) = c;
    *(u32 *)(s + 0x00) = 0;
    av1_fn_002c8df0(s, z, 0);
    return PS2_ADDR(s);
}
