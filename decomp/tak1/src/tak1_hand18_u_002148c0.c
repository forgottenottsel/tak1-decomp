/* Derived from GCC cp/exception.cc (__cp_pop_exception) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An exception on the stack of caught exceptions; addresses are 32-bit game addresses. */
typedef struct {
    s32 match;
    s16 language;
    s16 version;
    s32 value;
    s32 type;
    s32 cleanup;
    s32 caught;
    s32 next;
    s64 handlers;
    s32 original_value;
} Exception;

extern s32 av1_fn_00212b58(void);
extern s32 av1_fn_002169e8(s32 type);
extern void av1_fn_002147a0(s32 memory);
extern void av1_fn_00214698(void) __attribute__((noreturn));

/* Ends one handler of the exception; the last one unlinks, cleans up and frees it. */
void func_002148C0(s32 self) {
    Exception *p = (Exception *)PS2_PTR(self);
    s32 *q = (s32 *)PS2_PTR(av1_fn_00212b58());
    s32 cleanup;

    --p->handlers;
    if (p->handlers != 0 || (self == *q && !p->caught)) return;

    for (; *q != 0; q = &((Exception *)PS2_PTR(*q))->next) {
        if (*q == self) break;
    }
    if (*q == 0) av1_fn_00214698();

    cleanup = p->cleanup;
    *q = p->next;
    if (cleanup != 0) PS2_CALLFN(void, (s32, s32), cleanup)(p->value, 2);
    if (!av1_fn_002169e8(p->type)) av1_fn_002147a0(p->original_value);
    av1_fn_002147a0(self);
}
