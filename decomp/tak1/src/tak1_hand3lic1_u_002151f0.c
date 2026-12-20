#include "ps2_types.h"

/* Derived from libgcc frame.c (count_fdes) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_vu0_mmi.h"
s32 func_002151F0(s32 a0) {
s32 a1 = 0;
s32 a2 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
int c14 = 0;
(void)a1;
(void)a2;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v1;
(void)v1_1;
(void)a0;
a1 = *(s32 *)PS2_PTR(a0 + 0);
{ int c1 = (a1 == 0);
a2 = 0;
if (c1) goto L_00215230; }
{ int c3 = (0 == 0);
v0 = *(s32 *)PS2_PTR(a0 + 4);
if (c3) goto L_00215210; }
do {
a1 = v1;
v0 = *(s32 *)PS2_PTR(a0 + 4);
L_00215210:;
{ int c8 = (v0 == 0);
if (c8) goto L_00215220; }
v1_1 = *(s32 *)PS2_PTR(a0 + 8);
if (v1_1 != 0) a2 = (a2 + 1);
L_00215220:;
v0_2 = a0 + a1;
v1 = *(s32 *)PS2_PTR(v0_2 + 4);
c14 = (v1 != 0);
a0 = v0_2 + 4;
} while (c14);
L_00215230:;
v0_3 = a2;
return v0_3;
return 0;
}
