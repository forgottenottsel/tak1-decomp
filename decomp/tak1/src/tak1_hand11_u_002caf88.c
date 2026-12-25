/* Derived from zlib (huft_build), reconstructed from the retail binary.
 * Altered source version: not the original zlib software.
 * Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. SPDX-License-Identifier: Zlib
 * Full license text: LICENSES/Zlib.txt; see THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* inflate_huft: exop, bits, (pad), base */
typedef struct {
    u8 exop;
    u8 bits;
    u16 pad;
    u32 base;
} HUFT_002CAF88;

#define C0 *p++ = 0;
#define C2 C0 C0 C0 C0
#define C4 C2 C2 C2 C2

s32 func_002CAF88(u32 *b, u32 n, u32 s, u32 *d, u32 *e, u32 *t, u32 *m, HUFT_002CAF88 *hp, u32 *hn, u32 *v) {
    u32 a;
    u32 cnt[16];
    u32 f;
    s32 g;
    s32 h;
    u32 i;
    u32 j;
    s32 k;
    s32 l;
    u32 mask;
    u32 *p;
    HUFT_002CAF88 *q;
    HUFT_002CAF88 r;
    HUFT_002CAF88 *u[15];
    s32 w;
    u32 x[16];
    u32 *xp;
    s32 y;
    u32 z;

    /* count the codes of each bit length */
    p = cnt;
    C4
    p = b;
    i = n;
    do {
        cnt[*p++]++;
    } while (--i);
    if (cnt[0] == n) {
        *t = 0;
        *m = 0;
        return 0;
    }

    /* shortest and longest code lengths; clamp the lookup bits to them */
    l = *m;
    for (j = 1; j <= 15; j++) {
        if (cnt[j]) {
            break;
        }
    }
    k = j;
    if ((u32)l < j) {
        l = j;
    }
    for (i = 15; i; i--) {
        if (cnt[i]) {
            break;
        }
    }
    g = i;
    if ((u32)l > i) {
        l = i;
    }
    *m = l;

    /* reject over-subscribed sets; pad the longest length */
    for (y = 1 << j; j < i; j++, y <<= 1) {
        if ((y -= cnt[j]) < 0) {
            return -3;
        }
    }
    if ((y -= cnt[i]) < 0) {
        return -3;
    }
    cnt[i] += y;

    /* starting offsets per length */
    p = cnt + 1;
    x[1] = j = 0;
    xp = x + 2;
    while (--i) {
        *xp++ = (j += *p++);
    }

    /* symbols sorted by code length */
    p = b;
    i = 0;
    do {
        if ((j = *p++) != 0) {
            v[x[j]++] = i;
        }
    } while (++i < n);
    n = x[g];

    /* build the tables */
    x[0] = i = 0;
    p = v;
    h = -1;
    w = -l;
    u[0] = 0;
    q = 0;
    z = 0;

    for (; k <= g; k++) {
        a = cnt[k];
        while (a--) {
            while (k > w + l) {
                h++;
                w += l;
                z = g - w;
                z = z > (u32)l ? (u32)l : z;
                if ((f = 1 << (j = k - w)) > a + 1) {
                    f -= a + 1;
                    xp = cnt + k;
                    if (j < z) {
                        while (++j < z) {
                            if ((f <<= 1) <= *++xp) {
                                break;
                            }
                            f -= *xp;
                        }
                    }
                }
                z = 1 << j;
                if (*hn + z > 1440) {
                    return -3;
                }
                u[h] = q = hp + *hn;
                *hn += z;
                if (h) {
                    x[h] = i;
                    r.bits = (u8)l;
                    r.exop = (u8)j;
                    j = i >> (w - l);
                    r.base = (u32)(q - u[h - 1] - j);
                    u[h - 1][j] = r;
                } else {
                    *t = PS2_ADDR(q);
                }
            }

            r.bits = (u8)(k - w);
            if (p >= v + n) {
                r.exop = 128 + 64;
            } else if (*p < s) {
                r.exop = (u8)(*p < 256 ? 0 : 32 + 64);
                r.base = *p++;
            } else {
                r.exop = (u8)(e[*p - s] + 16 + 64);
                r.base = d[*p++ - s];
            }

            f = 1 << (k - w);
            for (j = i >> w; j < z; j += f) {
                q[j] = r;
            }

            for (j = 1 << (k - 1); i & j; j >>= 1) {
                i ^= j;
            }
            i ^= j;

            mask = (1 << w) - 1;
            while ((i & mask) != x[h]) {
                h--;
                w -= l;
                mask = (1 << w) - 1;
            }
        }
    }

    return y != 0 && g != 1 ? -5 : 0;
}
