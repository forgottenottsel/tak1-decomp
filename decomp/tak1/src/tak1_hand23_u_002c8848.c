/* Derived from zlib (deflate_slow), reconstructed from the retail binary.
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

/* Enters the string at pos into the hash table; head is the previous string with the same hash. */
#define INSERT_STRING(s, pos, hash_head) \
    (UPDATE_HASH(s, (s)->ins_h, WINDOW(s)[(pos) + (MIN_MATCH - 1)]), \
     PREV(s)[(pos) & (s)->w_mask] = (u16)(hash_head = HEAD(s)[(s)->ins_h]), \
     HEAD(s)[(s)->ins_h] = (u16)(pos))

#define D_CODE(dist) ((dist) < 256 ? av1_g_004113c8[dist] : av1_g_004113c8[256 + ((dist) >> 7)])

/* Record a literal, or a match, for the current block; full tells whether the block has to be flushed. */
#define TALLY_LITERAL(s, c, full) { \
    u8 cc = (c); \
    ((u16 *)PS2_PTR((s)->d_buf))[(s)->last_lit] = 0; \
    ((u8 *)PS2_PTR((s)->l_buf))[(s)->last_lit++] = cc; \
    (s)->dyn_ltree[cc].freq++; \
    full = ((s)->last_lit == (s)->lit_bufsize - 1); \
}
#define TALLY_MATCH(s, distance, length, full) { \
    u8 len = (u8)(length); \
    u16 dist = (u16)(distance); \
    ((u16 *)PS2_PTR((s)->d_buf))[(s)->last_lit] = dist; \
    ((u8 *)PS2_PTR((s)->l_buf))[(s)->last_lit++] = len; \
    dist--; \
    (s)->dyn_ltree[av1_g_004115c8[len] + 256 + 1].freq++; \
    (s)->dyn_dtree[D_CODE(dist)].freq++; \
    full = ((s)->last_lit == (s)->lit_bufsize - 1); \
}

enum { NEED_MORE, BLOCK_DONE, FINISH_STARTED, FINISH_DONE };
#define TOO_FAR 4096
#define NO_FLUSH 0
#define FINISH 4
#define FILTERED 1
#define HUFFMAN_ONLY 2

#define FLUSH_BLOCK_ONLY(s, eof) { \
    av1_fn_002cd0f0(s, (s)->block_start >= 0 ? &WINDOW(s)[(u32)(s)->block_start] : (u8 *)0, \
                    (u32)((s32)(s)->strstart - (s)->block_start), (eof)); \
    (s)->block_start = (s32)(s)->strstart; \
    av1_fn_002c77d0(STREAM(s)); \
}
#define FLUSH_BLOCK(s, eof) { \
    FLUSH_BLOCK_ONLY(s, eof); \
    if (STREAM(s)->avail_out == 0) return (eof) ? FINISH_STARTED : NEED_MORE; \
}

extern const u8 av1_g_004113c8[]; /* _dist_code */
extern const u8 av1_g_004115c8[]; /* _length_code */
extern void av1_fn_002c8030(void *state);                                       /* fill_window */
extern u32 av1_fn_002c7df8(void *state, u32 cur_match);                         /* longest_match */
extern void av1_fn_002cd0f0(void *state, u8 *buf, u32 stored_len, s32 eof);     /* _tr_flush_block */
extern void av1_fn_002c77d0(void *stream);                                      /* flush_pending */

/* deflate_slow: compresses with lazy matching: a match is taken only if the next position has no better one. */
s32 func_002C8848(DeflateState *s, s32 flush) {
    u32 hash_head = 0;
    s32 bflush;

    for (;;) {
        if (s->lookahead < MIN_LOOKAHEAD) {
            av1_fn_002c8030(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == NO_FLUSH) return NEED_MORE;
            if (s->lookahead == 0) break;
        }
        if (s->lookahead >= MIN_MATCH) INSERT_STRING(s, s->strstart, hash_head);
        s->prev_length = s->match_length;
        s->prev_match = s->match_start;
        s->match_length = MIN_MATCH - 1;
        if (hash_head != 0 && s->prev_length < s->max_lazy_match && s->strstart - hash_head <= MAX_DIST(s)) {
            if (s->strategy != HUFFMAN_ONLY) s->match_length = av1_fn_002c7df8(s, hash_head);
            if (s->match_length <= 5 && (s->strategy == FILTERED || (s->match_length == MIN_MATCH && s->strstart - s->match_start > TOO_FAR))) {
                s->match_length = MIN_MATCH - 1;
            }
        }
        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            u32 max_insert = s->strstart + s->lookahead - MIN_MATCH;
            TALLY_MATCH(s, s->strstart - 1 - s->prev_match, s->prev_length - MIN_MATCH, bflush);
            s->lookahead -= s->prev_length - 1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) INSERT_STRING(s, s->strstart, hash_head);
            } while (--s->prev_length != 0);
            s->match_available = 0;
            s->match_length = MIN_MATCH - 1;
            s->strstart++;
            if (bflush) FLUSH_BLOCK(s, 0);
        } else if (s->match_available) {
            TALLY_LITERAL(s, WINDOW(s)[s->strstart - 1], bflush);
            if (bflush) FLUSH_BLOCK_ONLY(s, 0);
            s->strstart++;
            s->lookahead--;
            if (STREAM(s)->avail_out == 0) return NEED_MORE;
        } else {
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }
    if (s->match_available) {
        TALLY_LITERAL(s, WINDOW(s)[s->strstart - 1], bflush);
        s->match_available = 0;
    }
    FLUSH_BLOCK(s, flush == FINISH);
    return flush == FINISH ? FINISH_DONE : BLOCK_DONE;
}
