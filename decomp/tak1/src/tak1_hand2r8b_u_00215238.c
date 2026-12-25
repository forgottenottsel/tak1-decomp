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
} Fde_215238;

typedef struct {
    s32 array; /* Fde_215238 ** */
    u32 count;
} Accu_215238;

void func_00215238(void *fde_p, void *accu_p, void *beg_p, void *end_p) {
    Fde_215238 *this_fde = (Fde_215238 *)fde_p;
    Accu_215238 *accu = (Accu_215238 *)accu_p;
    u8 **beg_ptr = (u8 **)beg_p;
    u8 **end_ptr = (u8 **)end_p;
    u8 *pc_begin = *beg_ptr;
    u8 *pc_end = *end_ptr;
    for (; this_fde->length != 0; this_fde = (Fde_215238 *)((u8 *)this_fde + this_fde->length + sizeof(this_fde->length))) {
        if (this_fde->cie_delta == 0 || this_fde->pc_begin == 0) {
            continue;
        }
        ((Fde_215238 **)PS2_PTR(accu->array))[accu->count++] = this_fde;
        if (((u8 *)PS2_PTR(this_fde->pc_begin)) < pc_begin) {
            pc_begin = (u8 *)PS2_PTR(this_fde->pc_begin);
        }
        if (((u8 *)PS2_PTR(this_fde->pc_begin)) + this_fde->pc_range > pc_end) {
            pc_end = ((u8 *)PS2_PTR(this_fde->pc_begin)) + this_fde->pc_range;
        }
    }
    *beg_ptr = pc_begin;
    *end_ptr = pc_end;
}
