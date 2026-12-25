/* Derived from zlib (send_tree), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u16 fc;
    u16 dl;
} CT_002CC380;

/* deflate_state, only the fields used here */
typedef struct {
    u8 pad0[0x8];
    u32 pending_buf;
    u8 pad1[0x8];
    u32 pending;
    u8 pad2[0xa74 - 0x18];
    CT_002CC380 bl_tree[2 * 19 + 1];
    u8 pad3[0x16b0 - 0xa74 - 4 * 39];
    u16 bi_buf;
    u16 pad4;
    s32 bi_valid;
} DS_002CC380;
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

void func_002CC380(DS_002CC380 *s, CT_002CC380 *tree, s32 max_code) {
    s32 n;
    s32 prevlen = -1;
    s32 curlen;
    s32 nextlen = tree[0].dl;
    s32 count = 0;
    s32 max_count = 7;
    s32 min_count = 4;

    if (nextlen == 0) {
        max_count = 138, min_count = 3;
    }
    for (n = 0; n <= max_code; n++) {
        curlen = nextlen;
        nextlen = tree[n + 1].dl;
        if (++count < max_count && curlen == nextlen) {
            continue;
        } else if (count < min_count) {
            do {
                send_code(s, curlen, BL_TREE(s));
            } while (--count != 0);
        } else if (curlen != 0) {
            if (curlen != prevlen) {
                send_code(s, curlen, BL_TREE(s));
                count--;
            }
            send_code(s, 16, BL_TREE(s));
            send_bits(s, count - 3, 2);
        } else if (count <= 10) {
            send_code(s, 17, BL_TREE(s));
            send_bits(s, count - 3, 3);
        } else {
            send_code(s, 18, BL_TREE(s));
            send_bits(s, count - 11, 7);
        }
        count = 0;
        prevlen = curlen;
        if (nextlen == 0) {
            max_count = 138, min_count = 3;
        } else if (curlen == nextlen) {
            max_count = 6, min_count = 3;
        } else {
            max_count = 7, min_count = 4;
        }
    }
}
