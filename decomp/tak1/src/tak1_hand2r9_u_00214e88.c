/* Derived from libgcc frame.c (fde_merge) (GCC 2.95), reconstructed from the retail binary.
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
} Fde_214e88;

typedef struct {
    s32 array; /* Fde_214e88 ** */
    u32 count;
} Vec_214e88;

static __inline__ s32 fde_compare_214e88(Fde_214e88 *x, Fde_214e88 *y) {
    return (s32)(((u8 *)PS2_PTR(x->pc_begin)) - ((u8 *)PS2_PTR(y->pc_begin)));
}

void func_00214E88(void *v1_p, void *v2_p) {
    Vec_214e88 *v1 = (Vec_214e88 *)v1_p;
    Vec_214e88 *v2 = (Vec_214e88 *)v2_p;
    u32 i1;
    u32 i2;
    u32 n2;
    Fde_214e88 *fde2;

    i2 = v2->count;
    n2 = v2->count;
    if (i2 > 0) {
        i1 = v1->count;
        do {
            i2--;
            fde2 = ((Fde_214e88 **)PS2_PTR(v2->array))[i2];
            while (i1 > 0 && fde_compare_214e88(((Fde_214e88 **)PS2_PTR(v1->array))[i1 - 1], fde2) > 0) {
                ((Fde_214e88 **)PS2_PTR(v1->array))[i1 + i2] = ((Fde_214e88 **)PS2_PTR(v1->array))[i1 - 1];
                i1--;
            }
            ((Fde_214e88 **)PS2_PTR(v1->array))[i1 + i2] = fde2;
        } while (i2 > 0);
        v1->count += n2;
    }
}
