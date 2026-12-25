#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_s9w11s3_g_004113c8[];
extern u8 av1_s9w11s3_g_004115c8[];
extern s32 av1_s9w11s3_g_00411f18[];
extern s32 av1_s9w11s3_g_00411f90[];
extern s32 av1_s9w11s3_g_00412568[];
extern s32 av1_s9w11s3_g_004125e0[];

struct s_002cd378_ct {
    u16 code;
    u16 len;
};

struct s_002cd378_state {
    u8 pad0[8];
    s32 pending_buf; /* u8 * */
    u8 padC[8];
    s32 pending;
    u8 pad18[0x1678];
    s32 l_buf; /* u8 * */
    u8 pad1694[4];
    u32 last_lit;
    s32 d_buf; /* u16 * */
    u8 pad16a0[0xc];
    s32 last_eob_len;
    u16 bi_buf;
    u8 pad16b2[2];
    s32 bi_valid;
};

#define PUT_SHORT(s, w) { \
    ((u8 *)PS2_PTR((s)->pending_buf))[(s)->pending++] = (u8)((w) & 0xff); \
    ((u8 *)PS2_PTR((s)->pending_buf))[(s)->pending++] = (u8)((u16)(w) >> 8); \
}

#define SEND_BITS(s, value, length) { \
    s32 len_ = (length); \
    if ((s)->bi_valid > 16 - len_) { \
        s32 val_ = (value); \
        (s)->bi_buf |= (val_ << (s)->bi_valid); \
        PUT_SHORT((s), (s)->bi_buf); \
        (s)->bi_buf = (u16)val_ >> (16 - (s)->bi_valid); \
        (s)->bi_valid += len_ - 16; \
    } else { \
        (s)->bi_buf |= (value) << (s)->bi_valid; \
        (s)->bi_valid += len_; \
    } \
}

#define SEND_CODE(s, c, tree) SEND_BITS((s), (tree)[c].code, (tree)[c].len)

#define D_CODE(dist) \
    ((dist) < 256 ? av1_s9w11s3_g_004113c8[dist] : av1_s9w11s3_g_004113c8[256 + ((dist) >> 7)])

void av1_s9w11s3_002cd378(void *arg0, void *arg1, void *arg2) {
    struct s_002cd378_state *s = (struct s_002cd378_state *)arg0;
    struct s_002cd378_ct *ltree = (struct s_002cd378_ct *)arg1;
    struct s_002cd378_ct *dtree = (struct s_002cd378_ct *)arg2;
    u32 dist;
    s32 lc;
    u32 lx = 0;
    u32 code;
    s32 extra;

    if (s->last_lit != 0) do {
        dist = ((u16 *)PS2_PTR(s->d_buf))[lx];
        lc = ((u8 *)PS2_PTR(s->l_buf))[lx++];
        if (dist == 0) {
            SEND_CODE(s, lc, ltree);
        } else {
            code = av1_s9w11s3_g_004115c8[lc];
            SEND_CODE(s, code + 256 + 1, ltree);
            extra = av1_s9w11s3_g_00411f18[code];
            if (extra != 0) {
                lc -= av1_s9w11s3_g_00412568[code];
                SEND_BITS(s, lc, extra);
            }
            dist--;
            code = D_CODE(dist);
            SEND_CODE(s, code, dtree);
            extra = av1_s9w11s3_g_00411f90[code];
            if (extra != 0) {
                dist -= av1_s9w11s3_g_004125e0[code];
                SEND_BITS(s, dist, extra);
            }
        }
    } while (lx < s->last_lit);

    SEND_CODE(s, 256, ltree);
    s->last_eob_len = ltree[256].len;
}
