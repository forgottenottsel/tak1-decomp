/* Derived from zlib (_tr_flush_block), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002cd848(u8 *s);
extern void av1_fn_002cbf80(void *s, void *desc);
extern s32 av1_fn_002cc980(u8 *s);
extern void av1_fn_002ccd50(u8 *s, u8 *buf, u32 stored_len, s32 eof);
extern u8 av1_g_00412070[];
extern u8 av1_g_004124f0[];
extern void av1_fn_002cd378(void *s, void *ltree, void *dtree);
extern void av1_fn_002cca38(u8 *s, s32 lcodes, s32 dcodes, s32 blcodes);
extern void av1_fn_002cba98(u8 *s);
extern void av1_fn_002cd9b8(u8 *s);

/* deflate_state fields */
#define PENDING_BUF(s) (*(u32 *)((s) + 0x8))
#define PENDING(s) (*(u32 *)((s) + 0x14))
#define BI_BUF(s) (*(u16 *)((s) + 0x16b0))
#define BI_VALID(s) (*(s32 *)((s) + 0x16b4))
#define DATA_TYPE(s) (*(u8 *)((s) + 0x1c))
#define LEVEL(s) (*(s32 *)((s) + 0x7c))
#define DYN_LTREE(s) ((s) + 0x8c)
#define DYN_DTREE(s) ((s) + 0x980)
#define L_DESC(s) ((s) + 0xb10)
#define D_DESC(s) ((s) + 0xb1c)
#define L_MAX_CODE(s) (*(s32 *)((s) + 0xb14))
#define D_MAX_CODE(s) (*(s32 *)((s) + 0xb20))
#define OPT_LEN(s) (*(u32 *)((s) + 0x16a0))
#define STATIC_LEN(s) (*(u32 *)((s) + 0x16a4))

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

void func_002CD0F0(u8 *s, u8 *buf, u32 stored_len, s32 eof) {
    u32 opt_lenb;
    u32 static_lenb;
    s32 max_blindex = 0;

    if (LEVEL(s) > 0) {
        if (DATA_TYPE(s) == 2) {
            av1_fn_002cd848(s);
        }
        av1_fn_002cbf80(s, L_DESC(s));
        av1_fn_002cbf80(s, D_DESC(s));
        max_blindex = av1_fn_002cc980(s);
        opt_lenb = (OPT_LEN(s) + 3 + 7) >> 3;
        static_lenb = (STATIC_LEN(s) + 3 + 7) >> 3;
        if (static_lenb <= opt_lenb) {
            opt_lenb = static_lenb;
        }
    } else {
        opt_lenb = static_lenb = stored_len + 5;
    }
    if (stored_len + 4 <= opt_lenb && buf != 0) {
        av1_fn_002ccd50(s, buf, stored_len, eof);
    } else if (static_lenb == opt_lenb) {
        send_bits(s, (1 << 1) + eof, 3);
        av1_fn_002cd378(s, av1_g_00412070, av1_g_004124f0);
    } else {
        send_bits(s, (2 << 1) + eof, 3);
        av1_fn_002cca38(s, L_MAX_CODE(s) + 1, D_MAX_CODE(s) + 1, max_blindex + 1);
        av1_fn_002cd378(s, DYN_LTREE(s), DYN_DTREE(s));
    }
    av1_fn_002cba98(s);
    if (eof) {
        av1_fn_002cd9b8(s);
    }
}
