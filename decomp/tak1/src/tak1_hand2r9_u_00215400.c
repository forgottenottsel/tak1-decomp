/* Derived from libgcc frame.c (find_fde) (GCC 2.95), reconstructed from the retail binary.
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
} Fde_215400;

typedef struct Object_215400 {
    s32 pc_begin; /* u8 * */
    s32 pc_end; /* u8 * */
    s32 fde_begin;
    s32 fde_array; /* Fde_215400 ** */
    u32 count;
    s32 next; /* struct Object_215400 * */
} Object_215400;

extern u8 av1_g_004352c8[];
extern void av1_fn_002152c0(void *ob);

void *func_00215400(void *pc_p) {
    u8 *pc = (u8 *)pc_p;
    Object_215400 *ob;
    u32 lo;
    u32 hi;
    u32 zero;

    for (ob = *(Object_215400 **)(void *)av1_g_004352c8; ob; ob = (struct Object_215400 *)PS2_PTR(ob->next)) {
        if (ob->pc_begin == 0) {
            av1_fn_002152c0(ob);
        }
        if (pc >= ((u8 *)PS2_PTR(ob->pc_begin)) && pc < ((u8 *)PS2_PTR(ob->pc_end))) {
            break;
        }
    }

    zero = 0;
    if (ob == 0) {
        return 0;
    }

    for (lo = zero, hi = ob->count; lo < hi;) {
        u32 i = (lo + hi) / 2;
        Fde_215400 *f = ((Fde_215400 **)PS2_PTR(ob->fde_array))[i];

        if (pc < ((u8 *)PS2_PTR(f->pc_begin))) {
            hi = i;
        } else if (pc >= ((u8 *)PS2_PTR(f->pc_begin)) + f->pc_range) {
            lo = i + 1;
        } else {
            return f;
        }
    }

    return 0;
}
