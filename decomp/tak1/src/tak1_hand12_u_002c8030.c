/* Derived from zlib (fill_window), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u16 freq; u16 code; } TreeNode;

/* z_stream, up to avail_out */
typedef struct { s32 next_in; u32 avail_in; u32 total_in; s32 next_out; u32 avail_out; } Stream;

/* deflate_state; pointers are kept as 32-bit addresses */
typedef struct {
    s32 strm;                /* 0x00 */
    u8 pad0004[0x20];
    u32 w_size;              /* 0x24 */
    u32 w_bits;
    u32 w_mask;              /* 0x2c */
    s32 window;              /* 0x30 */
    u32 window_size;         /* 0x34 */
    s32 prev;                /* 0x38 */
    s32 head;                /* 0x3c */
    u32 ins_h;               /* 0x40 */
    u32 hash_size;           /* 0x44 */
    u32 hash_bits;
    u32 hash_mask;           /* 0x4c */
    u32 hash_shift;          /* 0x50 */
    s32 block_start;         /* 0x54 */
    u32 match_length;        /* 0x58 */
    u32 prev_match;          /* 0x5c */
    s32 match_available;     /* 0x60 */
    u32 strstart;            /* 0x64 */
    u32 match_start;         /* 0x68 */
    u32 lookahead;           /* 0x6c */
    u32 prev_length;         /* 0x70 */
    u32 max_chain_length;
    u32 max_lazy_match;      /* 0x78 */
    s32 level;
    s32 strategy;            /* 0x80 */
    u32 good_match;
    s32 nice_match;
    TreeNode dyn_ltree[573]; /* 0x8c */
    TreeNode dyn_dtree[61];  /* 0x980 */
    u8 pad0a74[0xc1c];
    s32 l_buf;               /* 0x1690 */
    u32 lit_bufsize;         /* 0x1694 */
    u32 last_lit;            /* 0x1698 */
    s32 d_buf;               /* 0x169c */
} DeflateState;

#define STREAM(s) ((Stream *)PS2_PTR((s)->strm))
#define WINDOW(s) ((u8 *)PS2_PTR((s)->window))
#define PREV(s) ((u16 *)PS2_PTR((s)->prev))
#define HEAD(s) ((u16 *)PS2_PTR((s)->head))
#define MIN_MATCH 3
#define MIN_LOOKAHEAD 0x106
#define MAX_DIST(s) ((s)->w_size - MIN_LOOKAHEAD)

#define UPDATE_HASH(s, h, c) ((h) = (((h) << (s)->hash_shift) ^ (c)) & (s)->hash_mask)

extern void av1_fn_00380c84(void *to, const void *from, u32 size); /* memcpy */
extern u32 av1_fn_002c7ca0(void *stream, void *buffer, u32 size);  /* read_buf */

/* fill_window: tops up the lookahead, moving the upper half of the window down when it runs out of room. */
void func_002C8030(DeflateState *s) {
    u32 n, m;
    u16 *p;
    u32 more;
    u32 wsize = s->w_size;

    do {
        more = s->window_size - s->lookahead - s->strstart;
        if (more == 0 && s->strstart == 0 && s->lookahead == 0) {
            more = wsize;
        } else if (more == 0xffffffffU) {
            more--;
        } else if (s->strstart >= wsize + MAX_DIST(s)) {
            av1_fn_00380c84(WINDOW(s), WINDOW(s) + wsize, wsize);
            s->match_start -= wsize;
            s->strstart -= wsize;
            s->block_start -= (s32)wsize;
            n = s->hash_size;
            p = &HEAD(s)[n];
            do {
                m = *--p;
                *p = (u16)(m >= wsize ? m - wsize : 0);
            } while (--n);
            n = wsize;
            p = &PREV(s)[n];
            do {
                m = *--p;
                *p = (u16)(m >= wsize ? m - wsize : 0);
            } while (--n);
            more += wsize;
        }
        if (STREAM(s)->avail_in == 0) return;
        n = av1_fn_002c7ca0(STREAM(s), WINDOW(s) + s->strstart + s->lookahead, more);
        s->lookahead += n;
        if (s->lookahead >= MIN_MATCH) {
            s->ins_h = WINDOW(s)[s->strstart];
            UPDATE_HASH(s, s->ins_h, WINDOW(s)[s->strstart + 1]);
        }
    } while (s->lookahead < MIN_LOOKAHEAD && STREAM(s)->avail_in != 0);
}
