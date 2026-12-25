/* Derived from libgcc libgcc2.c (__divdi3) and longlong.h (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h" /* PS2_EE_MULTU */

extern const u8 av1_g_0041f970[]; /* number of significant bits in each byte value */

/* A 64-bit value and its two halves. */
typedef union {
    struct {
        s32 low;
        s32 high;
    } s;
    s64 ll;
} Wide;

#define LOW_HALF(x) ((u32)(x) & 0xffff)
#define HIGH_HALF(x) ((u32)(x) >> 16)

#define WORD_BITS 32

/* count = leading zero bits of the nonzero word x (written for any word size, as the original is). */
#define COUNT_LEADING_ZEROS(count, x)                                                             \
    do {                                                                                          \
        u32 word = (x);                                                                           \
        u32 shift;                                                                                \
        if (WORD_BITS <= 32) {                                                                    \
            shift = word < 0x10000 ? (word < 0x100 ? 0 : 8) : (word < 0x1000000 ? 16 : 24);       \
        } else {                                                                                  \
            for (shift = WORD_BITS - 8; shift > 0; shift -= 8)                                    \
                if (((word >> shift) & 0xff) != 0) break;                                         \
        }                                                                                         \
        (count) = WORD_BITS - (av1_g_0041f970[word >> shift] + shift);                                    \
    } while (0)

/* sh:sl = ah:al - bh:bl */
#define SUBTRACT_WIDE(sh, sl, ah, al, bh, bl) \
    do {                                      \
        u32 diff = (al) - (bl);               \
        (sh) = (ah) - (bh) - (diff > (al));   \
        (sl) = diff;                          \
    } while (0)

#define HALF_BASE 0x10000UL

/* q = n1:n0 / d and r = the remainder, one half-word of quotient at a time; d has its top bit set and n1 < d. */
#define DIVIDE_WIDE(q, r, n1, n0, d)                     \
    do {                                                 \
        u32 top = HIGH_HALF(d), bottom = LOW_HALF(d);    \
        u32 qh, ql, rh, rl, m;                           \
        rh = (n1) % top;                                 \
        qh = (n1) / top;                                 \
        m = qh * bottom;                                 \
        rh = rh * HALF_BASE | HIGH_HALF(n0);             \
        if (rh < m) {                                    \
            qh--, rh += (d);                             \
            if (rh >= (d) && rh < m) qh--, rh += (d);    \
        }                                                \
        rh -= m;                                         \
        rl = rh % top;                                   \
        ql = rh / top;                                   \
        m = ql * bottom;                                 \
        rl = rl * HALF_BASE | LOW_HALF(n0);              \
        if (rl < m) {                                    \
            ql--, rl += (d);                             \
            if (rl >= (d) && rl < m) ql--, rl += (d);    \
        }                                                \
        rl -= m;                                         \
        (q) = qh * HALF_BASE | ql;                       \
        (r) = rl;                                        \
    } while (0)

static __inline__ s64 negate(s64 u) {
    Wide w, uu;
    uu.ll = u;
    w.s.low = -uu.s.low;
    w.s.high = -uu.s.high - ((u32)w.s.low > 0);
    return w.ll;
}

/* Quotient of n / d; the remainder goes to *rp unless rp is null. */
static __inline__ u64 divide(u64 n, u64 d, u64 *rp) {
    Wide nn, dd, rr;
    u32 d0, d1, n0, n1, n2;
    u32 q0, q1;
    u32 b, bm;

    nn.ll = (s64)n;
    dd.ll = (s64)d;
    d0 = (u32)dd.s.low;
    d1 = (u32)dd.s.high;
    n0 = (u32)nn.s.low;
    n1 = (u32)nn.s.high;

    if (d1 == 0) {
        if (d0 > n1) {
            /* The quotient fits in one word. */
            COUNT_LEADING_ZEROS(bm, d0);
            if (bm != 0) {
                d0 = d0 << bm;
                n1 = (n1 << bm) | (n0 >> (32 - bm));
                n0 = n0 << bm;
            }
            DIVIDE_WIDE(q0, n0, n1, n0, d0);
            q1 = 0;
        } else {
            if (d0 == 0) d0 = 1 / d0; /* divide by zero on purpose */
            COUNT_LEADING_ZEROS(bm, d0);
            if (bm == 0) {
                n1 -= d0;
                q1 = 1;
            } else {
                b = 32 - bm;
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;
                DIVIDE_WIDE(q1, n1, n2, n1, d0);
            }
            DIVIDE_WIDE(q0, n0, n1, n0, d0);
        }
        if (rp != 0) {
            rr.s.low = (s32)(n0 >> bm);
            rr.s.high = 0;
            *rp = (u64)rr.ll;
        }
    } else if (d1 > n1) {
        q0 = 0;
        q1 = 0;
        if (rp != 0) {
            rr.s.low = (s32)n0;
            rr.s.high = (s32)n1;
            *rp = (u64)rr.ll;
        }
    } else {
        COUNT_LEADING_ZEROS(bm, d1);
        if (bm == 0) {
            if (n1 > d1 || n0 >= d0) {
                q0 = 1;
                SUBTRACT_WIDE(n1, n0, n1, n0, d1, d0);
            } else {
                q0 = 0;
            }
            q1 = 0;
            if (rp != 0) {
                rr.s.low = (s32)n0;
                rr.s.high = (s32)n1;
                *rp = (u64)rr.ll;
            }
        } else {
            u32 m1, m0;
            b = 32 - bm;
            d1 = (d1 << bm) | (d0 >> b);
            d0 = d0 << bm;
            n2 = n1 >> b;
            n1 = (n1 << bm) | (n0 >> b);
            n0 = n0 << bm;
            DIVIDE_WIDE(q0, n1, n2, n1, d1);
            PS2_EE_MULTU(m1, m0, q0, d0);
            if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                q0--;
                SUBTRACT_WIDE(m1, m0, m1, m0, d1, d0);
            }
            q1 = 0;
            if (rp != 0) {
                SUBTRACT_WIDE(n1, n0, n1, n0, m1, m0);
                rr.s.low = (s32)((n1 << b) | (n0 >> bm));
                rr.s.high = (s32)(n1 >> bm);
                *rp = (u64)rr.ll;
            }
        }
    }

    {
        Wide ww;
        ww.s.low = (s32)q0;
        ww.s.high = (s32)q1;
        return (u64)ww.ll;
    }
}

s64 func_00390CB8(s64 u, s64 v) {
    s32 negative = 0;
    Wide uu, vv;
    s64 w;

    uu.ll = u;
    vv.ll = v;
    if (uu.s.high < 0) {
        negative = ~negative;
        uu.ll = negate(uu.ll);
    }
    if (vv.s.high < 0) {
        negative = ~negative;
        vv.ll = negate(vv.ll);
    }
    w = (s64)divide((u64)uu.ll, (u64)vv.ll, 0);
    if (negative) w = negate(w);
    return w;
}
