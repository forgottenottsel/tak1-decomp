/* Derived from zlib (_tr_align), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002cd918(u8 *s);
extern u16 av1_g_00412070[];

/* deflate_state fields */
#define PENDING_BUF(s) (*(u32 *)((s) + 0x8))
#define PENDING(s) (*(u32 *)((s) + 0x14))
#define BI_BUF(s) (*(u16 *)((s) + 0x16b0))
#define BI_VALID(s) (*(s32 *)((s) + 0x16b4))
#define LAST_EOB_LEN(s) (*(s32 *)((s) + 0x16ac))
#define send_code(s, c, tree) send_bits(s, (tree)[(c) * 2], (tree)[(c) * 2 + 1])

#define put_byte(s, c) \
    { \
        *(u8 *)PS2_PTR(PENDING_BUF(s) + PENDING(s)++) = (u8)(c); \
    }
#define put_short(s, w) \
    { \
        put_byte(s, (u8)((w) & 0xff)); \
        put_byte(s, (u8)((u16)(w) >> 8)); \
    }
#define send_bits(s, value, length) \
    { \
        s32 len = length; \
        if (BI_VALID(s) > 16 - len) { \
            s32 val = value; \
            BI_BUF(s) |= (val << BI_VALID(s)); \
            put_short(s, BI_BUF(s)); \
            BI_BUF(s) = (u16)val >> (16 - BI_VALID(s)); \
            BI_VALID(s) += len - 16; \
        } else { \
            BI_BUF(s) |= (value) << BI_VALID(s); \
            BI_VALID(s) += len; \
        } \
    }

void func_002CCE18(u8 *s) {
    send_bits(s, 1 << 1, 3);
    send_code(s, 256, av1_g_00412070);
    av1_fn_002cd918(s);
    if (1 + LAST_EOB_LEN(s) + 10 - BI_VALID(s) < 9) {
        send_bits(s, 1 << 1, 3);
        send_code(s, 256, av1_g_00412070);
        av1_fn_002cd918(s);
    }
    LAST_EOB_LEN(s) = 7;
}
