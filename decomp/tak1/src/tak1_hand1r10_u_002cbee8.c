/* Derived from zlib (gen_codes), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_002cd8e8(u32 x, s32 n);

void func_002CBEE8(u16 *tree, s32 max_code, u16 *bl_count) {
    u16 next_code[16];
    u16 code = 0;
    s32 bits;
    s32 n;

    for (bits = 1; bits <= 15; bits++) {
        next_code[bits] = code = (code + bl_count[bits - 1]) << 1;
    }
    for (n = 0; n <= max_code; n++) {
        s32 len = tree[n * 2 + 1];

        if (len == 0) {
            continue;
        }
        tree[n * 2] = (u16)av1_fn_002cd8e8(next_code[len]++, len);
    }
}
