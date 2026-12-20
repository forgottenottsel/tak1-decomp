/* Derived from libgcc frame.c (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Object_2159b0 {
    void *pc_begin;
    void *pc_end;
    void *fde_begin;
    void *fde_array;
    u32 count;
    struct Object_2159b0 *next;
} Object_2159b0;

extern u8 av1_g_004352c8[];
extern void av1_fn_00383290(void *p);
extern void av1_fn_003830d0(void) __attribute__((noreturn));

void *func_002159B0(void *begin) {
    Object_2159b0 **p = (Object_2159b0 **)(void *)av1_g_004352c8;
    while (*p) {
        if ((*p)->fde_begin == begin) {
            Object_2159b0 *ob = *p;
            *p = (*p)->next;
            if (ob->pc_begin) {
                av1_fn_00383290(ob->fde_array);
            }
            return (void *)ob;
        }
        p = &((*p)->next);
    }
    av1_fn_003830d0();
}
