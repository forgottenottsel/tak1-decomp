/* Derived from newlib stdlib qsort.c (qsort), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef s32 (*Compare)(const void *a, const void *b);

/* How to exchange two items: one 8-byte word, several words, or single bytes. */
enum { ONE_WORD, WORDS, BYTES };

#define swap_type(a, es) (((u32)PS2_ADDR(a) % sizeof(s64)) || (es) % sizeof(s64) ? BYTES : (es) == sizeof(s64) ? ONE_WORD : WORDS)

#define swap_items(TYPE, a, b, n)     \
    {                                 \
        s64 i = (n) / sizeof(TYPE);   \
        TYPE *pi = (TYPE *)(void *)(a); \
        TYPE *pj = (TYPE *)(void *)(b); \
        do {                          \
            TYPE t = *pi;             \
            *pi++ = *pj;              \
            *pj++ = t;                \
        } while (--i > 0);            \
    }

static __inline__ void swap_range(char *a, char *b, s32 n, s32 type) {
    if (type <= WORDS) swap_items(s64, a, b, (u32)n)
    else swap_items(char, a, b, (u32)n)
}

#define swap(a, b)                              \
    if (type == ONE_WORD) {                     \
        s64 t = *(s64 *)(void *)(a);            \
        *(s64 *)(void *)(a) = *(s64 *)(void *)(b); \
        *(s64 *)(void *)(b) = t;                \
    } else {                                    \
        swap_range(a, b, (s32)es, type);        \
    }

static __inline__ char *median(char *a, char *b, char *c, Compare cmp) {
    return cmp(a, b) < 0 ? (cmp(b, c) < 0 ? b : (cmp(a, c) < 0 ? c : a))
                         : (cmp(b, c) > 0 ? b : (cmp(a, c) < 0 ? a : c));
}

extern void av1_fn_003836b8(void *items, u32 n, u32 es, Compare cmp); /* this function */

/* Quicksort (Bentley and McIlroy): items equal to the pivot are gathered at both ends, then moved to the middle. */
void func_003836B8(void *items, u32 n, u32 es, Compare cmp) {
    char *a = (char *)items;
    char *pa, *pb, *pc, *pd, *pl, *pm, *pn;
    s32 d, r, type, swapped;

loop:
    type = swap_type(a, es);
    swapped = 0;
    if (n < 7) { /* insertion sort */
        for (pm = a + es; pm < a + n * es; pm += es)
            for (pl = pm; pl > a && cmp(pl - es, pl) > 0; pl -= es) swap(pl, pl - es)
        return;
    }
    pm = a + (n / 2) * es;
    if (n > 7) {
        pl = a;
        pn = a + (n - 1) * es;
        if (n > 40) { /* the median of nine */
            d = (s32)((n / 8) * es);
            pl = median(pl, pl + d, pl + 2 * d, cmp);
            pm = median(pm - d, pm, pm + d, cmp);
            pn = median(pn - 2 * d, pn - d, pn, cmp);
        }
        pm = median(pl, pm, pn, cmp);
    }
    swap(a, pm)
    pa = pb = a + es;
    pc = pd = a + (n - 1) * es;
    for (;;) {
        while (pb <= pc && (r = cmp(pb, a)) <= 0) {
            if (r == 0) {
                swapped = 1;
                swap(pa, pb)
                pa += es;
            }
            pb += es;
        }
        while (pb <= pc && (r = cmp(pc, a)) >= 0) {
            if (r == 0) {
                swapped = 1;
                swap(pc, pd)
                pd -= es;
            }
            pc -= es;
        }
        if (pb > pc) break;
        swap(pb, pc)
        swapped = 1;
        pb += es;
        pc -= es;
    }
    if (swapped == 0) { /* nearly sorted: insertion sort */
        for (pm = a + es; pm < a + n * es; pm += es)
            for (pl = pm; pl > a && cmp(pl - es, pl) > 0; pl -= es) swap(pl, pl - es)
        return;
    }

    pn = a + n * es;
    r = (s32)(pa - a < pb - pa ? pa - a : pb - pa);
    if (r > 0) swap_range(a, pb - r, r, type);
    r = (s32)((u32)(pd - pc) < (u32)(pn - pd) - es ? (u32)(pd - pc) : (u32)(pn - pd) - es);
    if (r > 0) swap_range(pb, pn - r, r, type);
    if ((u32)(r = (s32)(pb - pa)) > es) av1_fn_003836b8(a, (u32)r / es, es, cmp);
    if ((u32)(r = (s32)(pd - pc)) > es) {
        a = pn - r;
        n = (u32)r / es;
        goto loop;
    }
}
