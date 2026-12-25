/* Derived from zlib (send_all_trees), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002cc380(void *s, void *tree, s32 max_code);
extern u8 av1_g_00412058[];

typedef struct {
    u16 fc;
    u16 dl;
} CT_002CCA38;

/* deflate_state, only the fields used here */
typedef struct {
    u8 pad0[0x8];
    u32 pending_buf;
    u8 pad1[0x8];
    u32 pending;
    u8 pad2[0x8c - 0x18];
    CT_002CCA38 dyn_ltree[2 * 286 + 1];
    CT_002CCA38 dyn_dtree[2 * 30 + 1];
    CT_002CCA38 bl_tree[2 * 19 + 1];
    u8 pad3[0x16b0 - 0xa74 - 4 * 39];
    u16 bi_buf;
    u16 pad4;
    s32 bi_valid;
} DS_002CCA38;
#define PENDING_BUF(s) ((s)->pending_buf)
#define PENDING(s) ((s)->pending)
#define BI_BUF(s) ((s)->bi_buf)
#define BI_VALID(s) ((s)->bi_valid)
#define BL_TREE(s) ((s)->bl_tree)
#define send_code(s, c, tree) send_bits(s, (tree)[c].fc, (tree)[c].dl)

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

void func_002CCA38(DS_002CCA38 *s, s32 lcodes, s32 dcodes, s32 blcodes) {
    s32 rank;

    send_bits(s, lcodes - 257, 5);
    send_bits(s, dcodes - 1, 5);
    send_bits(s, blcodes - 4, 4);
    for (rank = 0; rank < blcodes; rank++) {
        send_bits(s, s->bl_tree[av1_g_00412058[rank]].dl, 3);
    }
    av1_fn_002cc380(s, s->dyn_ltree, lcodes - 1);
    av1_fn_002cc380(s, s->dyn_dtree, dcodes - 1);
}
