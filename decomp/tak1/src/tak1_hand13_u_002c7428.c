/* Derived from zlib (deflateInit2_), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042a0d0;     /* my_version */
extern s32 av1_g_003e6fe0[];    /* z_errmsg[Z_NEED_DICT - Z_MEM_ERROR] */
extern u8 av1_g_002cdbe8[];     /* zcalloc */
extern u8 av1_g_002cdc38[];     /* zcfree */
extern s32 av1_fn_002c76e8(void *strm);   /* deflateReset */
extern s32 av1_fn_002c7bb0(void *strm);   /* deflateEnd */

typedef struct {
    u8 pad_00[0x18];
    s32 msg;             /* 0x18 */
    s32 state;           /* 0x1c: DeflateState */
    s32 zalloc;          /* 0x20 */
    s32 zfree;           /* 0x24 */
    s32 opaque;          /* 0x28 */
    u8 pad_2c[0xc];
} ZStream;

/* deflate_state, only the fields used here */
typedef struct {
    s32 strm;            /* 0x00 */
    s32 status;
    s32 pending_buf;     /* 0x08 */
    u32 pending_buf_size; /* 0x0c */
    u8 pad_10[8];
    s32 noheader;        /* 0x18 */
    u8 data_type;
    u8 method;           /* 0x1d */
    u8 pad_1e[6];
    u32 w_size;          /* 0x24 */
    u32 w_bits;          /* 0x28 */
    u32 w_mask;          /* 0x2c */
    s32 window;          /* 0x30 */
    u32 window_size;
    s32 prev;            /* 0x38 */
    s32 head;            /* 0x3c */
    u32 ins_h;
    u32 hash_size;       /* 0x44 */
    u32 hash_bits;       /* 0x48 */
    u32 hash_mask;       /* 0x4c */
    u32 hash_shift;      /* 0x50 */
    u8 pad_54[0x28];
    s32 level;           /* 0x7c */
    s32 strategy;        /* 0x80 */
    u8 pad_84[0x160c];
    s32 l_buf;           /* 0x1690 */
    u32 lit_bufsize;     /* 0x1694 */
    u32 last_lit;
    s32 d_buf;           /* 0x169c */
    u8 pad_16a0[0x18];
} DeflateState;

#define Z_STREAM_ERROR (-2)
#define Z_MEM_ERROR (-4)
#define Z_VERSION_ERROR (-6)
#define Z_DEFLATED 8
#define Z_HUFFMAN_ONLY 2
#define MAX_MEM_LEVEL 9
#define MIN_MATCH 3
#define ZALLOC(strm, items, size) PS2_CALLFN(s32, (s32, u32, u32), (strm)->zalloc)((strm)->opaque, (items), (size))

s32 func_002C7428(ZStream *strm, s32 level, s32 method, s32 windowBits, s32 memLevel, s32 strategy, const char *version,
                  s32 stream_size) {
    DeflateState *s;
    s32 noheader = 0;
    u16 *overlay;
    if (version == 0 || version[0] != ((const char *)PS2_PTR(av1_gp_0042a0d0))[0] || stream_size != sizeof(ZStream)) {
        return Z_VERSION_ERROR;
    }
    if (strm == 0) {
        return Z_STREAM_ERROR;
    }
    strm->msg = 0;
    if (strm->zalloc == 0) {
        strm->zalloc = PS2_ADDR(av1_g_002cdbe8);
        strm->opaque = 0;
    }
    if (strm->zfree == 0) {
        strm->zfree = PS2_ADDR(av1_g_002cdc38);
    }
    if (level == -1) {
        level = 6;
    }
    if (windowBits < 0) {
        noheader = 1;
        windowBits = -windowBits;
    }
    if (memLevel < 1 || memLevel > MAX_MEM_LEVEL || method != Z_DEFLATED || windowBits < 9 || windowBits > 15 || level < 0 ||
        level > 9 || strategy < 0 || strategy > Z_HUFFMAN_ONLY) {
        return Z_STREAM_ERROR;
    }
    s = (DeflateState *)PS2_PTR(ZALLOC(strm, 1, sizeof(DeflateState)));
    if (s == 0) {
        return Z_MEM_ERROR;
    }
    strm->state = PS2_ADDR(s);
    s->strm = PS2_ADDR(strm);
    s->noheader = noheader;
    s->w_bits = (u32)windowBits;
    s->w_size = 1 << s->w_bits;
    s->w_mask = s->w_size - 1;
    s->hash_bits = (u32)memLevel + 7;
    s->hash_size = 1 << s->hash_bits;
    s->hash_mask = s->hash_size - 1;
    s->hash_shift = (s->hash_bits + MIN_MATCH - 1) / MIN_MATCH;
    s->window = ZALLOC(strm, s->w_size, 2 * sizeof(u8));
    s->prev = ZALLOC(strm, s->w_size, sizeof(u16));
    s->head = ZALLOC(strm, s->hash_size, sizeof(u16));
    s->lit_bufsize = 1 << (memLevel + 6);
    overlay = (u16 *)PS2_PTR(ZALLOC(strm, s->lit_bufsize, sizeof(u16) + 2));
    s->pending_buf = PS2_ADDR(overlay);
    s->pending_buf_size = (u32)((u64)s->lit_bufsize * (sizeof(u16) + 2));
    if (s->window == 0 || s->prev == 0 || s->head == 0 || s->pending_buf == 0) {
        strm->msg = av1_g_003e6fe0[0];
        av1_fn_002c7bb0(strm);
        return Z_MEM_ERROR;
    }
    s->d_buf = PS2_ADDR(overlay + s->lit_bufsize / sizeof(u16));
    s->l_buf = (s32)((u32)s->pending_buf + (1 + sizeof(u16)) * s->lit_bufsize);
    s->level = level;
    s->strategy = strategy;
    s->method = (u8)method;
    return av1_fn_002c76e8(strm);
}
