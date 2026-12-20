/* Derived from zlib (inflateInit2_), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_002cdbe8[];
extern u8 av1_g_002cdc38[];
extern s32 av1_fn_002ca898(u8 *self);
extern u8 av1_g_002c6f40[];
extern u32 av1_fn_002c8ea0(u8 *z, u32 c, u32 w);
extern s32 av1_fn_002ca838(u8 *z);

#define ZALLOC(z, n, sz) PS2_CALLFN(u32, (u32, u32, u32), *(u32 *)((z) + 0x20))(*(u32 *)((z) + 0x28), (n), (sz))
#define MSG(z) (*(u32 *)((z) + 0x18))
#define ZALLOCFN(z) (*(u32 *)((z) + 0x20))
#define ZFREEFN(z) (*(u32 *)((z) + 0x24))
#define OPAQUE(z) (*(u32 *)((z) + 0x28))
#define STATE(z) (*(u32 *)((z) + 0x1c))
#define ST(z) ((u8 *)PS2_PTR(STATE(z)))
#define S_NOWRAP(z) (*(s32 *)(ST(z) + 0x0c))
#define S_WBITS(z) (*(u32 *)(ST(z) + 0x10))
#define S_BLOCKS(z) (*(u32 *)(ST(z) + 0x14))

s32 func_002CA908(u8 *z, s32 w, const char *version, s32 stream_size) {
    if (version == 0 || version[0] != '1' || stream_size != 0x38) {
        return -6;
    }
    if (z == 0) {
        return -2;
    }
    MSG(z) = 0;
    if (ZALLOCFN(z) == 0) {
        ZALLOCFN(z) = PS2_ADDR(av1_g_002cdbe8);
        OPAQUE(z) = 0;
    }
    if (ZFREEFN(z) == 0) {
        ZFREEFN(z) = PS2_ADDR(av1_g_002cdc38);
    }
    if ((STATE(z) = ZALLOC(z, 1, 0x18)) == 0) {
        return -4;
    }
    S_BLOCKS(z) = 0;
    S_NOWRAP(z) = 0;
    if (w < 0) {
        w = -w;
        S_NOWRAP(z) = 1;
    }
    if (w < 8 || w > 15) {
        av1_fn_002ca898(z);
        return -2;
    }
    S_WBITS(z) = w;
    if ((S_BLOCKS(z) = av1_fn_002c8ea0(z, S_NOWRAP(z) ? 0 : PS2_ADDR(av1_g_002c6f40), 1 << w)) == 0) {
        av1_fn_002ca898(z);
        return -4;
    }
    av1_fn_002ca838(z);
    return 0;
}
