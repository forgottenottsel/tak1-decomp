#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d098(s32, s32, s32, s32);
extern s32 av1_fn_0021d208(s32);
extern s32 av1_fn_0021d348();

void func_002F4558(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 s0 = 0;
s32 s1 = 0;
(void)v0;
(void)v1;
(void)a2;
(void)a3;
(void)t0;
(void)s0;
(void)s1;
(void)a0;
(void)a1;
s0 = a0;
v0 = *(s32 *)PS2_PTR(s0 + 20);
{ int c6 = (v0 != 0);
s1 = a1;
if (c6) goto L_002f4594; }
{ int c8 = (s1 == 0);
v0 = 0;
if (c8) goto L_002f46dc; }
a0 = *(s32 *)PS2_PTR(s1 + 0);
a0 = a0 << 2;
v0 = av1_fn_0021d208(a0);
{ int c13 = (v0 != 0);
*(s32 *)PS2_PTR(s0 + 32) = v0;
if (c13) goto L_002f459c; }
L_002f4594:;
{ int c15 = (0 == 0);
v0 = 0;
if (c15) goto L_002f46dc; }
L_002f459c:;
a0 = *(s32 *)PS2_PTR(s1 + 0);
a0 = a0 << 2;
v0 = av1_fn_0021d208(a0);
{ int c20 = (v0 != 0);
*(s32 *)PS2_PTR(s0 + 36) = v0;
if (c20) goto L_002f45cc; }
a0 = *(s32 *)PS2_PTR(s0 + 32);
{ int c23 = (a0 == 0);
v0 = 0;
if (c23) goto L_002f46dc; }
v0 = av1_fn_0021d348(a0);
{ int c27 = (0 == 0);
v0 = 0;
if (c27) goto L_002f46dc; }
L_002f45cc:;
v0 = *(s32 *)PS2_PTR(s1 + 0);
a3 = 0;
a2 = *(s32 *)PS2_PTR(s1 + 8);
a1 = 0;
{ int c33 = (v0 <= 0);
a0 = v0;
if (c33) goto L_002f4664; }
t0 = 0;
L_002f45e8:;
v0 = *(s32 *)PS2_PTR(s1 + 12);
v0 = t0 + v0;
v1 = *(u8 *)PS2_PTR(v0 + 8);
{ int c39 = (v1 == 0);
v0 = a2 < a0;
if (c39) goto L_002f4624; }
v0 = *(s32 *)PS2_PTR(s1 + 8);
v0 = a1 < v0;
{ int c43 = (v0 == 0);
v0 = a3 << 2;
if (c43) goto L_002f4678; }
a0 = *(s32 *)PS2_PTR(s0 + 32);
v1 = a1 << 2;
v0 = v0 + a0;
*(s32 *)PS2_PTR(v0 + 0) = a1;
{ int c49 = (0 == 0);
a1 = a1 + 1;
if (c49) goto L_002f4640; }
L_002f4624:;
{ int c51 = (v0 == 0);
v0 = a3 << 2;
if (c51) goto L_002f4678; }
a0 = *(s32 *)PS2_PTR(s0 + 32);
v1 = a2 << 2;
v0 = v0 + a0;
*(s32 *)PS2_PTR(v0 + 0) = a2;
a2 = a2 + 1;
L_002f4640:;
v0 = *(s32 *)PS2_PTR(s0 + 36);
v1 = v1 + v0;
*(s32 *)PS2_PTR(v1 + 0) = a3;
v0 = *(s32 *)PS2_PTR(s1 + 0);
a3 = a3 + 1;
a0 = v0;
v0 = a3 < v0;
{ int c65 = (v0 != 0);
t0 = t0 + 12;
if (c65) goto L_002f45e8; }
L_002f4664:;
v0 = *(s32 *)PS2_PTR(s1 + 8);
{ int c68 = (a1 != v0);
if (c68) { a0 = *(s32 *)PS2_PTR(s0 + 32); goto L_002f467c; } }
{ int c70 = (a2 == a0);
if (c70) { *(s32 *)PS2_PTR(s0 + 20) = s1; goto L_002f46b0; } }
L_002f4678:;
a0 = *(s32 *)PS2_PTR(s0 + 32);
L_002f467c:;
{ int c73 = (a0 == 0);
if (c73) { a0 = *(s32 *)PS2_PTR(s0 + 36); goto L_002f4690; } }
v0 = av1_fn_0021d348(a0, a1, a2, a3);
a0 = *(s32 *)PS2_PTR(s0 + 36);
L_002f4690:;
{ int c78 = (a0 == 0);
if (c78) { *(s32 *)PS2_PTR(s0 + 36) = 0; goto L_002f46a4; } }
v0 = av1_fn_0021d348(a0);
*(s32 *)PS2_PTR(s0 + 36) = 0;
L_002f46a4:;
v0 = 0;
{ int c84 = (0 == 0);
*(s32 *)PS2_PTR(s0 + 32) = 0;
if (c84) goto L_002f46dc; }
L_002f46b0:;
v0 = 1;
v1 = *(s32 *)PS2_PTR(s1 + 8);
*(s32 *)PS2_PTR(s0 + 24) = v1;
a1 = *(s32 *)PS2_PTR(s1 + 0);
a0 = a1 << 1;
*(s32 *)PS2_PTR(s0 + 28) = a1;
a0 = a0 - v1;
a0 = a1 + v1;
a0 = a0 >> 1;
*(s32 *)PS2_PTR(s0 + 0) = a0;
L_002f46dc:;
return;
}
