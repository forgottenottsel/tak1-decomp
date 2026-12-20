#include "ps2_vu0_mmi.h"

s32 func_002BE028(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0) {
s32 t1 = 0;
s32 v0 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
(void)t1;
(void)v0;
(void)v1;
(void)f0;
(void)a0;
(void)a1;
(void)a2;
(void)a3;
(void)t0;
a1 = a1 << 2;
t1 = a2;
a0 = a0 + a1;
{ int c3 = (a3 == 0);
a2 = *(s32 *)PS2_PTR(a0 + 240);
if (c3) goto L_002be048; }
v1 = *(u8 *)PS2_PTR(a2 + 8);
{ int c6 = (0 == 0);
a1 = 4;
if (c6) goto L_002be060; }
L_002be048:;
{ int c8 = (t0 == 0);
a1 = 5;
if (c8) goto L_002be058; }
{ int c10 = (0 == 0);
v1 = *(u8 *)PS2_PTR(a2 + 8);
if (c10) goto L_002be060; }
L_002be058:;
v1 = *(u8 *)PS2_PTR(a2 + 8);
a1 = 3;
L_002be060:;
a0 = *(s32 *)PS2_PTR(a2 + 52);
v1 = v1 + 1;
v0 = v1 << 24;
*(s8 *)PS2_PTR(a2 + 8) = v1;
v0 = v0 >> 24;
a0 = a0 + v0;
*(s8 *)PS2_PTR(a0 + 0) = a1;
v0 = *(s8 *)PS2_PTR(a2 + 8);
v1 = *(s32 *)PS2_PTR(a2 + 48);
f0 = ((union { s32 i; f32 f; }){t1}).f;
v0 = v0 << 2;
v0 = v0 + v1;
*(f32 *)PS2_PTR(v0 + 0) = f0;
return v0;
return 0;
}
