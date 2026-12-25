/* Derived from newlib (strtod.c _strtod_r, from David M. Gay's dtoa), reconstructed from the retail binary.
 * Altered source version. Copyright (C) 1991 by AT&T; dtoa permission notice.
 * SPDX-License-Identifier: LicenseRef-dtoa
 * See THIRD_PARTY_NOTICES.md and LICENSES/LicenseRef-dtoa.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An integer of any size, in 32-bit words from the lowest. */
typedef struct {
    s32 next;
    s32 k; /* room for 1 << k words */
    s32 room;
    s32 sign;
    s32 used;
    u32 x[1];
} Bigint;

typedef union {
    f64 d;
    struct {
        u32 lo, hi;
    } w;
} Double;

/* The FPU is single precision only: double arithmetic is done by library calls. */
#define ADD av1_fn_00213de8
extern f64 ADD(f64 a, f64 b); /* a + b */
#define SUB av1_fn_00213e40
extern f64 SUB(f64 a, f64 b); /* a - b */
#define MUL av1_fn_00213ea8
extern f64 MUL(f64 a, f64 b); /* a * b */
#define DIV av1_fn_00214150
extern f64 DIV(f64 a, f64 b); /* a / b */
#define COMPARE av1_fn_002143d0
extern s32 COMPARE(f64 a, f64 b); /* negative, 0 or positive as a < b, a == b or a > b */
#define FROM_INT av1_fn_00214420
extern f64 FROM_INT(s32 i);

#define TO_INT av1_fn_002144d8
extern s32 TO_INT(f64 x);
#define FROM_S64 av1_fn_00391630
extern f64 FROM_S64(s64 i);
#define TO_S64 av1_fn_003913a8
extern s64 TO_S64(f64 x);

extern void *av1_fn_00380c84(void *dst, const void *src, u32 n); /* memcpy */
extern void *av1_fn_00389fc0(void *reent, s32 k);                /* allocates a Bigint */
extern void av1_fn_0038a068(void *reent, void *b);               /* frees one */
extern void *av1_fn_0038a1a8(void *reent, const char *s, s32 nd0, s32 nd, u32 first9); /* digits to Bigint */
extern void *av1_fn_0038a428(void *reent, s32 i);                /* int to Bigint */
extern void *av1_fn_0038a460(void *reent, void *a, void *b);     /* a * b */
extern void *av1_fn_0038a678(void *reent, void *b, s32 k);       /* b * 5**k */
extern void *av1_fn_0038a778(void *reent, void *b, s32 k);       /* b << k */
extern s32 av1_fn_0038a8d8(void *a, void *b);                    /* compares */
extern void *av1_fn_0038a940(void *reent, void *a, void *b);     /* a - b, with its sign */
extern f64 av1_fn_0038aad0(f64 x);                               /* the value of the last bit of x */
extern void *av1_fn_0038ad30(void *reent, f64 d, s32 *e, s32 *bits);
extern f64 av1_fn_0038aeb0(void *a, void *b);                    /* a / b */

extern const f64 av1_g_0041f528[]; /* 1e0 to 1e22 */
extern const f64 av1_g_0041f5f0[]; /* 1e16, 1e32, 1e64, 1e128, 1e256 */
extern const f64 av1_g_0041f618[]; /* 1e-16, 1e-32, 1e-64, 1e-128, 1e-256 */
extern const f64 av1_g_0041efd8;   /* infinity */
#define TENS av1_g_0041f528
#define BIG_TENS av1_g_0041f5f0
#define TINY_TENS av1_g_0041f618
#define HUGE_VALUE av1_g_0041efd8

#define ERANGE 34
#define DIGITS 15          /* decimal digits a double always holds */
#define MAX_TEN_EXACT 22   /* the largest exact power of ten */
#define MAX_TEN 308
#define BIG_TENS_COUNT 5
#define P 53               /* bits of precision */
#define BIAS 1023
#define MAX_EXP 1024
#define MIN_EXP (-1022)
#define EXP_MASK 0x7ff00000U
#define EXP_ONE 0x100000U
#define FRAC_MASK 0xfffffU
#define BIG_HI (FRAC_MASK | EXP_ONE * (MAX_EXP + BIAS - 1)) /* the largest double */
#define BIG_LO 0xffffffffU
#define TINY_HI 0U /* the smallest one */
#define TINY_LO 1U

#define hi(x) ((x).w.hi)
#define lo(x) ((x).w.lo)

static __inline__ f64 from_u32(u32 x) {
    f64 d = FROM_INT((s32)x);
    if ((s32)x < 0) d = ADD(d, 4294967296.0);
    return d;
}

static __inline__ f64 from_u64(u64 x) {
    f64 d;
    if ((s64)x >= 0) return FROM_S64((s64)x);
    d = FROM_S64((s64)((x & 1) | (x >> 1))); /* half of it, keeping the lost bit for rounding */
    return ADD(d, d);
}

/* Text to double, correctly rounded: an estimate in floating point is corrected with exact integers. */
f64 func_003840C8(void *reent, const char *start, char **end) {
    s32 bb2, bb5, bbe, bd2, bd5, bbbits, bs2, c, minus, e1, exp_minus, i, j, k, nd, nd0, nf, nz, nz0, sign;
    s64 e;
    const char *s, *s0, *s1;
    f64 aadj, aadj1, adj, scale, result;
    s64 L;
    u64 z;
    u32 y;
    Double rv, rv0;
    Bigint *bb, *bb1, *bd, *bd0, *bs, *delta;

    sign = nz0 = nz = 0;
    rv.d = 0.0;
    for (s = start;; s++) {
        switch (*s) {
        case '-':
            sign = 1;
            /* fall through */
        case '+':
            if (*++s) goto after_sign;
            /* fall through */
        case 0:
            s = start;
            goto ret;
        case '\t':
        case '\n':
        case '\v':
        case '\f':
        case '\r':
        case ' ':
            continue;
        default:
            goto after_sign;
        }
    }
after_sign:
    if (*s == '0') {
        nz0 = 1;
        while (*++s == '0') {
        }
        if (!*s) goto ret;
    }

    /* The first 9 digits go to y, the next 7 to z. */
    s0 = s;
    z = 0;
    y = 0;
    for (nd = nf = 0; (c = *s) >= '0' && c <= '9'; nd++, s++) {
        if (nd < 9) y = 10 * y + (u32)c - '0';
        else if (nd < 16) z = 10 * z + (u64)c - '0';
    }
    nd0 = nd;
    if (c == '.') {
        c = *++s;
        if (!nd) {
            for (; c == '0'; c = *++s) nz++;
            if (c > '0' && c <= '9') {
                s0 = s;
                nf += nz;
                nz = 0;
                goto have_digit;
            }
            goto digits_done;
        }
        for (; c >= '0' && c <= '9'; c = *++s) {
        have_digit:
            nz++;
            if (c -= '0') {
                nf += nz;
                for (i = 1; i < nz; i++) {
                    if (nd++ < 9) y *= 10;
                    else if (nd <= DIGITS + 1) z *= 10;
                }
                if (nd++ < 9) y = 10 * y + (u32)c;
                else if (nd <= DIGITS + 1) z = 10 * z + (u64)c;
                nz = 0;
            }
        }
    }
digits_done:
    e = 0;
    if (c == 'e' || c == 'E') {
        if (!nd && !nz && !nz0) {
            s = start;
            goto ret;
        }
        start = s;
        exp_minus = 0;
        switch (c = *++s) {
        case '-':
            exp_minus = 1;
            /* fall through */
        case '+':
            c = *++s;
        }
        if (c >= '0' && c <= '9') {
            while (c == '0') c = *++s;
            if (c > '0' && c <= '9') {
                e = c - '0';
                s1 = s;
                while ((c = *++s) >= '0' && c <= '9') e = 10 * e + c - '0';
                if (s - s1 > 8) e = 9999999; /* too long: may have overflowed */
                if (exp_minus) e = -e;
            } else {
                e = 0;
            }
        } else {
            s = start;
        }
    }
    if (!nd) {
        if (!nz && !nz0) s = start;
        goto ret;
    }
    e1 = (s32)(e -= nf);

    /* The value is now y (and z) with nd digits, times 10**e. */
    if (!nd0) nd0 = nd;
    k = nd < DIGITS + 1 ? nd : DIGITS + 1;
    rv.d = from_u32(y);
    if (k > 9) rv.d = ADD(MUL(TENS[k - 9], rv.d), from_u64(z));
    bd0 = 0;
    if (nd <= DIGITS) { /* both factors may be exact */
        if (!e) goto ret;
        if (e > 0) {
            if (e <= MAX_TEN_EXACT) {
                rv.d = MUL(TENS[e], rv.d);
                goto ret;
            }
            i = DIGITS - nd;
            if (e <= MAX_TEN_EXACT + i) {
                e -= i;
                rv.d = MUL(TENS[i], rv.d);
                rv.d = MUL(TENS[e], rv.d);
                goto ret;
            }
        } else if (e >= -MAX_TEN_EXACT) {
            rv.d = DIV(rv.d, TENS[-e]);
            goto ret;
        }
    }
    e1 += nd - k;

    /* The starting estimate, rv * 10**e1. */
    if (e1 > 0) {
        if ((i = e1 & 15) != 0) rv.d = MUL(TENS[i], rv.d);
        if (e1 &= ~15) {
            if (e1 > MAX_TEN) {
            overflow:
                *(s32 *)reent = ERANGE;
                rv.d = HUGE_VALUE;
                if (bd0) goto free_all;
                goto ret;
            }
            if (e1 >>= 4) {
                for (j = 0; e1 > 1; j++, e1 >>= 1)
                    if (e1 & 1) rv.d = MUL(BIG_TENS[j], rv.d);
                /* The last multiplication could overflow. */
                hi(rv) -= P * EXP_ONE;
                rv.d = MUL(BIG_TENS[j], rv.d);
                if ((z = hi(rv) & EXP_MASK) > EXP_ONE * (MAX_EXP + BIAS - P)) goto overflow;
                if (z > EXP_ONE * (MAX_EXP + BIAS - 1 - P)) {
                    hi(rv) = BIG_HI;
                    lo(rv) = BIG_LO;
                } else {
                    hi(rv) += P * EXP_ONE;
                }
            }
        }
    } else if (e1 < 0) {
        e1 = -e1;
        if ((i = e1 & 15) != 0) rv.d = DIV(rv.d, TENS[i]);
        if (e1 &= ~15) {
            e1 >>= 4;
            if (e1 >= 1 << BIG_TENS_COUNT) goto underflow;
            for (j = 0; e1 > 1; j++, e1 >>= 1)
                if (e1 & 1) rv.d = MUL(TINY_TENS[j], rv.d);
            /* The last multiplication could underflow. */
            rv0.d = rv.d;
            scale = TINY_TENS[j];
            rv.d = MUL(scale, rv.d);
            if (COMPARE(rv.d, 0.0) == 0) {
                rv.d = ADD(rv0.d, rv0.d);
                rv.d = MUL(scale, rv.d);
                if (COMPARE(rv.d, 0.0) == 0) {
                underflow:
                    rv.d = 0.0;
                    *(s32 *)reent = ERANGE;
                    if (bd0) goto free_all;
                    goto ret;
                }
                hi(rv) = TINY_HI; /* the loop below will improve on this */
                lo(rv) = TINY_LO;
            }
        }
    }

    /* Correct the estimate: bd is the value of the digits, bb the one of rv, bs half its last bit, all at one scale. */
    bd0 = (Bigint *)av1_fn_0038a1a8(reent, s0, nd0, nd, y);
    for (;;) {
        bd = (Bigint *)av1_fn_00389fc0(reent, bd0->k);
        av1_fn_00380c84(&bd->sign, &bd0->sign, (u32)bd0->used * sizeof(u32) + 2 * sizeof(s32));
        bb = (Bigint *)av1_fn_0038ad30(reent, rv.d, &bbe, &bbbits);
        bs = (Bigint *)av1_fn_0038a428(reent, 1);

        if (e >= 0) {
            bb2 = bb5 = 0;
            bd2 = bd5 = (s32)e;
        } else {
            bb2 = bb5 = (s32)-e;
            bd2 = bd5 = 0;
        }
        if (bbe >= 0) bb2 += bbe;
        else bd2 -= bbe;
        bs2 = bb2;
        i = bbe + bbbits - 1; /* the exponent of rv */
        if (i < MIN_EXP) j = bbe + (P - MIN_EXP);
        else j = P + 1 - bbbits;
        bb2 += j;
        bd2 += j;
        i = bb2 < bd2 ? bb2 : bd2;
        if (i > bs2) i = bs2;
        if (i > 0) { /* drop common factors of 2 */
            bb2 -= i;
            bd2 -= i;
            bs2 -= i;
        }
        if (bb5 > 0) {
            bs = (Bigint *)av1_fn_0038a678(reent, bs, bb5);
            bb1 = (Bigint *)av1_fn_0038a460(reent, bs, bb);
            av1_fn_0038a068(reent, bb);
            bb = bb1;
        }
        if (bb2 > 0) bb = (Bigint *)av1_fn_0038a778(reent, bb, bb2);
        if (bd5 > 0) bd = (Bigint *)av1_fn_0038a678(reent, bd, bd5);
        if (bd2 > 0) bd = (Bigint *)av1_fn_0038a778(reent, bd, bd2);
        if (bs2 > 0) bs = (Bigint *)av1_fn_0038a778(reent, bs, bs2);
        delta = (Bigint *)av1_fn_0038a940(reent, bb, bd);
        minus = delta->sign;
        delta->sign = 0;
        i = av1_fn_0038a8d8(delta, bs);
        if (i < 0) {
            /* Less than half a bit off: done, unless rv is a power of two, where the bit below is smaller. */
            if (minus || lo(rv) || hi(rv) & FRAC_MASK) break;
            delta = (Bigint *)av1_fn_0038a778(reent, delta, 1);
            if (av1_fn_0038a8d8(delta, bs) > 0) goto step_down;
            break;
        }
        if (i == 0) { /* exactly half: round to even */
            if (minus) {
                if ((hi(rv) & FRAC_MASK) == FRAC_MASK && lo(rv) == 0xffffffffU) {
                    hi(rv) = (hi(rv) & EXP_MASK) + EXP_ONE;
                    lo(rv) = 0;
                    break;
                }
            } else if (!(hi(rv) & FRAC_MASK) && !lo(rv)) {
            step_down:
                L = (hi(rv) & EXP_MASK) - EXP_ONE;
                hi(rv) = (u32)(L | FRAC_MASK);
                lo(rv) = 0xffffffffU;
                break;
            }
            if (!(lo(rv) & 1)) break;
            if (minus) {
                rv.d = ADD(av1_fn_0038aad0(rv.d), rv.d);
            } else {
                rv.d = SUB(rv.d, av1_fn_0038aad0(rv.d));
                if (COMPARE(rv.d, 0.0) == 0) goto underflow;
            }
            break;
        }
        if (COMPARE(aadj = av1_fn_0038aeb0(delta, bs), 2.0) <= 0) {
            if (minus) {
                aadj = aadj1 = 1.0;
            } else if (lo(rv) || hi(rv) & FRAC_MASK) {
                if (lo(rv) == TINY_LO && !hi(rv)) goto underflow;
                aadj = 1.0;
                aadj1 = -1.0;
            } else { /* a power of two, to be rounded down */
                if (COMPARE(aadj, 1.0) < 0) aadj = 0.5;
                else aadj = MUL(aadj, 0.5);
                aadj1 = SUB(0.0, aadj);
            }
        } else {
            aadj = MUL(aadj, 0.5);
            aadj1 = aadj;
            if (!minus) aadj1 = SUB(0.0, aadj);
        }
        y = hi(rv) & EXP_MASK;

        if (y == EXP_ONE * (MAX_EXP + BIAS - 1)) { /* may overflow */
            rv0.d = rv.d;
            hi(rv) -= P * EXP_ONE;
            adj = MUL(aadj1, av1_fn_0038aad0(rv.d));
            rv.d = ADD(adj, rv.d);
            if ((hi(rv) & EXP_MASK) >= EXP_ONE * (MAX_EXP + BIAS - P)) {
                if (hi(rv0) == BIG_HI && lo(rv0) == BIG_LO) goto overflow;
                hi(rv) = BIG_HI;
                lo(rv) = BIG_LO;
                goto next;
            }
            hi(rv) += P * EXP_ONE;
        } else {
            /* Round the correction, so that denormals are not rounded twice. */
            if (y <= (P - 1) * EXP_ONE && COMPARE(aadj, 1.0) >= 0) {
                aadj1 = FROM_INT(TO_INT(ADD(aadj, 0.5)));
                if (!minus) aadj1 = SUB(0.0, aadj1);
            }
            adj = MUL(aadj1, av1_fn_0038aad0(rv.d));
            rv.d = ADD(adj, rv.d);
        }
        z = hi(rv) & EXP_MASK;
        if (y == z) { /* can it stop here? */
            L = TO_S64(aadj);
            aadj = SUB(aadj, FROM_S64(L));
            if (minus || lo(rv) || hi(rv) & FRAC_MASK) {
                if (COMPARE(aadj, 0.4999999) < 0 || COMPARE(aadj, 0.5000001) > 0) break;
            } else if (COMPARE(aadj, 0.4999999 / 2) < 0) {
                break;
            }
        }
    next:
        av1_fn_0038a068(reent, bb);
        av1_fn_0038a068(reent, bd);
        av1_fn_0038a068(reent, bs);
        av1_fn_0038a068(reent, delta);
    }
free_all:
    av1_fn_0038a068(reent, bb);
    av1_fn_0038a068(reent, bd);
    av1_fn_0038a068(reent, bs);
    av1_fn_0038a068(reent, bd0);
    av1_fn_0038a068(reent, delta);
ret:
    if (end) *end = (char *)PS2_PTR(PS2_ADDR(s));
    result = rv.d;
    if (sign) result = SUB(0.0, result);
    return result;
}
