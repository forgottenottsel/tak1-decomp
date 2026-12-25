#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_g_003e6fd8;
extern u8 *av1_g_003e6fe4;
/* moved */
extern void av1_fn_002c7798(void *a0, u32 a1);
extern void av1_fn_002c77d0(void *self);
extern void av1_fn_002ccd50(u8 *s, u8 *buf, u32 stored_len, s32 eof);
extern void av1_fn_002cce18(u8 *s);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct z_stream_s {
    s32 next_in;       /* 0x00 */
    u32 avail_in;      /* 0x04 */
    u32 total_in;      /* 0x08 */
    s32 next_out;      /* 0x0c */
    u32 avail_out;     /* 0x10 */
    u32 total_out;     /* 0x14 */
    s32 msg;           /* 0x18 */
    s32 state;       /* 0x1c */
    u8 pad20[0x10];
    u32 adler;         /* 0x30 */
} z_stream;

typedef struct deflate_state_s {
    s32 strm;    /* 0x00 */
    s32 status;        /* 0x04 */
    u8 pad08[0x0c];
    u32 pending;       /* 0x14 */
    s32 noheader;      /* 0x18 */
    u8 pad1c[0x04];
    s32 last_flush;    /* 0x20 */
    u8 pad24[0x04];
    u32 w_bits;        /* 0x28 */
    u8 pad2c[0x10];
    s32 head;         /* 0x3c */
    u8 pad40[0x04];
    u32 hash_size;     /* 0x44 */
    u8 pad48[0x1c];
    s32 preset_dict;   /* 0x64 */
    u8 pad68[0x04];
    u32 lookahead;     /* 0x6c */
    u8 pad70[0x0c];
    s32 level;         /* 0x7c */
} deflate_state;

typedef s32 (*compress_func)(deflate_state *s, s32 flush);

typedef struct config_s {
    u16 good_length;
    u16 max_lazy;
    u16 nice_length;
    u16 max_chain;
    s32 func;
} config;
extern const void *av1_g_00411c60[][3];

s32 func_002C7880(z_stream *strm, s32 flush) {
    s32 old_flush;
    deflate_state *s;

    if (strm == (z_stream *)0 || strm->state == 0 || flush > 4 || flush < 0) {
        return -2;
    }
    s = (deflate_state *)PS2_PTR(strm->state);

    if (strm->next_out == 0 ||
        (strm->next_in == 0 && strm->avail_in != 0) ||
        (s->status == 666 && flush != 4)) {
        strm->msg = PS2_ADDR(av1_g_003e6fd8);
        return -2;
    }
    if (strm->avail_out == 0) {
        strm->msg = PS2_ADDR(av1_g_003e6fe4);
        return -5;
    }

    s->strm = PS2_ADDR(strm);
    old_flush = s->last_flush;
    s->last_flush = flush;

    if (s->status == 42) {
        u32 header = (8 + ((s->w_bits - 8) << 4)) << 8;
        u32 level_flags = (u32)((s->level - 1) >> 1);

        if (level_flags > 3) {
            level_flags = 3;
        }
        header |= (level_flags << 6);
        if (s->preset_dict != 0) {
            header |= 0x20;
        }
        header += 31 - (header % 31);

        s->status = 113;
        av1_fn_002c7798(s, header);

        if (s->preset_dict != 0) {
            av1_fn_002c7798(s, (u32)(strm->adler >> 16));
            av1_fn_002c7798(s, (u32)(strm->adler & 0xffff));
        }
        strm->adler = 1;
    }

    if (s->pending != 0) {
        av1_fn_002c77d0(strm);
        if (strm->avail_out == 0) {
            s->last_flush = -1;
            return 0;
        }
    } else if (strm->avail_in == 0 && flush <= old_flush && flush != 4) {
        strm->msg = PS2_ADDR(av1_g_003e6fe4);
        return -5;
    }

    if (s->status == 666 && strm->avail_in != 0) {
        strm->msg = PS2_ADDR(av1_g_003e6fe4);
        return -5;
    }

    if (strm->avail_in != 0 || s->lookahead != 0 || (flush != 0 && s->status != 666)) {
        s32 bstate;
        bstate = (*(__extension__ (compress_func)av1_g_00411c60[s->level][2]))(s, flush);

        if (bstate == 2 || bstate == 3) {
            s->status = 666;
        }
        if (bstate == 0 || bstate == 2) {
            if (strm->avail_out == 0) {
                s->last_flush = -1;
            }
            return 0;
        }
        if (bstate == 1) {
            if (flush == 1) {
                av1_fn_002cce18((u8 *)s);
            } else {
                av1_fn_002ccd50((u8 *)s, (u8 *)0, 0, 0);
                if (flush == 3) {
                    ((u16 *)PS2_PTR(s->head))[s->hash_size - 1] = 0;
                    av1_fn_00380e38((u16 *)PS2_PTR(s->head), 0, (s->hash_size - 1) * 2);
                }
            }
            av1_fn_002c77d0(strm);
            if (strm->avail_out == 0) {
                s->last_flush = -1;
                return 0;
            }
        }
    }

    if (flush != 4) {
        return 0;
    }
    if (s->noheader != 0) {
        return 1;
    }

    av1_fn_002c7798(s, (u32)(strm->adler >> 16));
    av1_fn_002c7798(s, (u32)(strm->adler & 0xffff));
    av1_fn_002c77d0(strm);
    s->noheader = -1;
    return s->pending != 0 ? 0 : 1;
}
