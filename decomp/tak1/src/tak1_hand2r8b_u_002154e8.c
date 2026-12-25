/* Derived from libgcc frame.c (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 augmentation; /* char * */
    s32 eh_ptr;
    s32 code_align;
    s32 data_align;
    u32 ra_regno;
} CieInfo_2154e8;

typedef union {
    s32 p;
} __attribute__((packed)) Unaligned_2154e8;

extern u8 av1_g_0040d2a0[];
extern u8 av1_g_0040d2a8[];
extern s32 av1_fn_003811d0(const char *s1, const char *s2);
extern u32 av1_fn_00381438(const char *s);
extern void *av1_fn_00214df0(void *p, void *val);
extern void *av1_fn_00214e38(void *p, void *val);

void *func_002154E8(void *f_p, void *c_p) {
    u8 *f = (u8 *)f_p;
    CieInfo_2154e8 *c = (CieInfo_2154e8 *)c_p;
    u8 *p;
    s32 i;

    c->augmentation = PS2_ADDR((char *)(f + 4 - *(s32 *)(f + 4) + 9));

    if (av1_fn_003811d0((char *)PS2_PTR(c->augmentation), (const char *)av1_g_0040d2a0) != 0
        && av1_fn_003811d0((char *)PS2_PTR(c->augmentation), (const char *)av1_g_0040d2a8) != 0
        && ((char *)PS2_PTR(c->augmentation))[0] != 'z') {
        return 0;
    }

    p = (u8 *)PS2_PTR(c->augmentation) + av1_fn_00381438((char *)PS2_PTR(c->augmentation)) + 1;

    if (av1_fn_003811d0((char *)PS2_PTR(c->augmentation), (const char *)av1_g_0040d2a8) == 0) {
        c->eh_ptr = ((Unaligned_2154e8 *)p)->p;
        p += 4;
    } else {
        c->eh_ptr = 0;
    }

    p = (u8 *)av1_fn_00214df0(p, &c->code_align);
    p = (u8 *)av1_fn_00214e38(p, &c->data_align);
    c->ra_regno = *p++;

    if (((char *)PS2_PTR(c->augmentation))[0] == 'z') {
        p = (u8 *)av1_fn_00214df0(p, &i);
        p += i;
    }

    return p;
}
