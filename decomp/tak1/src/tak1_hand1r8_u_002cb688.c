/* Derived from zlib (inflate_trees_dynamic), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002caf88(u32, u32, u32, u32, u32, u32, u32, u32, void *, u32);
extern u8 av1_g_00411d28[];
extern u8 av1_g_00411da8[];
extern u8 av1_g_00411318[];
extern u8 av1_g_00411340[];
extern u8 av1_g_00411e28[];
extern u8 av1_g_00411ea0[];
extern u8 av1_g_00411360[];
extern u8 av1_g_00411380[];
extern u8 av1_g_004113a0[];

#define ZALLOC(z, n, sz) \
    PS2_CALLFN(u32, (u32, u32, u32), *(u32 *)((z) + 0x20))(*(u32 *)((z) + 0x28), (n), (sz))
#define ZFREE(z, a) PS2_CALLFN(void, (u32, u32), *(u32 *)((z) + 0x24))(*(u32 *)((z) + 0x28), (a))
#define MSG(z) (*(u32 *)((z) + 0x18))

s32 func_002CB688(u32 nl, u32 nd, u32 c, u32 bl, u32 bd, u32 tl, u32 td, u32 hp, u8 *z) {
    s32 r;
    u32 hn = 0;
    u32 v;
    if ((v = ZALLOC(z, 288, 4)) == 0) {
        return -4;
    }
    r = av1_fn_002caf88(c, nl, 257, PS2_ADDR(av1_g_00411d28), PS2_ADDR(av1_g_00411da8), tl, bl, hp, &hn, v);
    if (r != 0 || *(u32 *)PS2_PTR(bl) == 0) {
        if (r == -3) {
            MSG(z) = PS2_ADDR(av1_g_00411318);
        } else if (r != -4) {
            MSG(z) = PS2_ADDR(av1_g_00411340);
            r = -3;
        }
        ZFREE(z, v);
        return r;
    }
    r = av1_fn_002caf88(c + nl * 4, nd, 0, PS2_ADDR(av1_g_00411e28), PS2_ADDR(av1_g_00411ea0), td, bd, hp, &hn, v);
    if (r != 0 || (*(u32 *)PS2_PTR(bd) == 0 && nl > 257)) {
        if (r == -3) {
            MSG(z) = PS2_ADDR(av1_g_00411360);
        } else if (r == -5) {
            MSG(z) = PS2_ADDR(av1_g_00411380);
            r = -3;
        } else if (r != -4) {
            MSG(z) = PS2_ADDR(av1_g_004113a0);
            r = -3;
        }
        ZFREE(z, v);
        return r;
    }
    ZFREE(z, v);
    return 0;
}
