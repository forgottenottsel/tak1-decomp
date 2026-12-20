/* Derived from zlib (inflate_trees_bits), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002caf88(u32, u32, u32, u32, u32, u32, u32, u32, void *, u32);
extern u8 av1_g_004112c8[];
extern u8 av1_g_004112f0[];

#define ZALLOC(z, n, sz) \
    PS2_CALLFN(u32, (u32, u32, u32), *(u32 *)((z) + 0x20))(*(u32 *)((z) + 0x28), (n), (sz))
#define ZFREE(z, a) PS2_CALLFN(void, (u32, u32), *(u32 *)((z) + 0x24))(*(u32 *)((z) + 0x28), (a))
#define MSG(z) (*(u32 *)((z) + 0x18))

s32 func_002CB588(u32 c, u32 bb, u32 tb, u32 hp, u8 *z) {
    s32 r;
    u32 hn = 0;
    u32 v;
    if ((v = ZALLOC(z, 19, 4)) == 0) {
        return -4;
    }
    r = av1_fn_002caf88(c, 19, 19, 0, 0, tb, bb, hp, &hn, v);
    if (r == -3) {
        MSG(z) = PS2_ADDR(av1_g_004112c8);
    } else if (r == -5 || *(u32 *)PS2_PTR(bb) == 0) {
        MSG(z) = PS2_ADDR(av1_g_004112f0);
        r = -3;
    }
    ZFREE(z, v);
    return r;
}
