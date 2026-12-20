/* Derived from libgcc frame.c (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    void *pc_begin;
    void *pc_end;
    void *fde_begin;
    void **fde_array;
    u32 count;
    void *next;
} Object_2152c0;

typedef struct {
    void **array;
    u32 count;
} Vec_2152c0;

typedef struct {
    Vec_2152c0 linear;
    Vec_2152c0 erratic;
    void *pc_begin;
    void *pc_end;
} Locals_2152c0;

extern u32 av1_fn_002151f0(void *f);
extern void *av1_fn_00383240(u32 n);
extern void av1_fn_00215238(void *f, void *accu, void *beg, void *end);
extern void *av1_fn_00214f88(void *accu, u32 count);

void func_002152C0(void *ob_p) {
    Object_2152c0 *ob = (Object_2152c0 *)ob_p;
    u32 count;
    Locals_2152c0 l;

    if (ob->fde_array) {
        void **p = ob->fde_array;
        for (count = 0; *p; ++p) {
            count += av1_fn_002151f0(*p);
        }
    } else {
        count = av1_fn_002151f0(ob->fde_begin);
    }

    ob->count = count;

    l.linear.array = (void **)av1_fn_00383240(sizeof(u32) * count);
    l.erratic.array = (void **)av1_fn_00383240(sizeof(u32) * count);
    l.linear.count = 0;
    l.erratic.count = 0;
    l.pc_begin = PS2_PTR(0xffffffffU);
    l.pc_end = 0;

    if (ob->fde_array) {
        void **p = ob->fde_array;
        for (; *p; ++p) {
            av1_fn_00215238(*p, &l, &l.pc_begin, &l.pc_end);
        }
    } else {
        av1_fn_00215238(ob->fde_begin, &l, &l.pc_begin, &l.pc_end);
    }

    ob->fde_array = (void **)av1_fn_00214f88(&l, count);
    ob->pc_begin = l.pc_begin;
    ob->pc_end = l.pc_end;
}
