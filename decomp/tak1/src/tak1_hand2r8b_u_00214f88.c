/* Derived from libgcc frame.c (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u32 length;
    s32 cie_delta;
    s32 pc_begin; /* u8 * */
    u32 pc_range;
} Fde_214f88;

typedef struct {
    s32 array; /* Fde_214f88 ** */
    u32 count;
} Vec_214f88;

typedef struct {
    Vec_214f88 linear;
    Vec_214f88 erratic;
} Accu_214f88;

extern void av1_fn_003830d0(void) __attribute__((noreturn));
extern void av1_fn_00215c00(void *linear, void *erratic);
extern void av1_fn_00214e88(void *v1, void *v2);
extern void av1_fn_00383290(void *p);

static __inline__ s32 fde_compare_214f88(Fde_214f88 *x, Fde_214f88 *y) {
    return (s32)(((u8 *)PS2_PTR(x->pc_begin)) - ((u8 *)PS2_PTR(y->pc_begin)));
}

#define SWAP_214f88(x, y) do { Fde_214f88 *tmp = x; x = y; y = tmp; } while (0)

static __inline__ void frame_heapsort_214f88(Vec_214f88 *erratic) {
    Fde_214f88 **a = (Fde_214f88 **)PS2_PTR(erratic->array);
    u32 n = erratic->count;
    u32 m = n;
    u32 i;

    while (m > 0) {
        m--;
        for (i = m; 2 * i + 1 < n;) {
            if (2 * i + 2 < n
                && fde_compare_214f88(a[2 * i + 2], a[2 * i + 1]) > 0
                && fde_compare_214f88(a[2 * i + 2], a[i]) > 0) {
                SWAP_214f88(a[i], a[2 * i + 2]);
                i = 2 * i + 2;
            } else if (fde_compare_214f88(a[2 * i + 1], a[i]) > 0) {
                SWAP_214f88(a[i], a[2 * i + 1]);
                i = 2 * i + 1;
            } else {
                break;
            }
        }
    }
    while (n > 1) {
        n--;
        SWAP_214f88(a[0], a[n]);
        for (i = 0; 2 * i + 1 < n;) {
            if (2 * i + 2 < n
                && fde_compare_214f88(a[2 * i + 2], a[2 * i + 1]) > 0
                && fde_compare_214f88(a[2 * i + 2], a[i]) > 0) {
                SWAP_214f88(a[i], a[2 * i + 2]);
                i = 2 * i + 2;
            } else if (fde_compare_214f88(a[2 * i + 1], a[i]) > 0) {
                SWAP_214f88(a[i], a[2 * i + 1]);
                i = 2 * i + 1;
            } else {
                break;
            }
        }
    }
}

void *func_00214F88(void *accu_p, u32 count) {
    Accu_214f88 *accu = (Accu_214f88 *)accu_p;
    if (accu->linear.count != count) {
        av1_fn_003830d0();
    }
    av1_fn_00215c00(&accu->linear, &accu->erratic);
    if (accu->linear.count + accu->erratic.count != count) {
        av1_fn_003830d0();
    }
    frame_heapsort_214f88(&accu->erratic);
    av1_fn_00214e88(&accu->linear, &accu->erratic);
    av1_fn_00383290((Fde_214f88 **)PS2_PTR(accu->erratic.array));
    return (Fde_214f88 **)PS2_PTR(accu->linear.array);
}
