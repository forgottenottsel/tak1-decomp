#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00212798(f32);
extern s32 av1_fn_0021d208(s32, s32, s32);
extern s32 av1_fn_0021d348(s32, s32, s32);
extern s32 av1_fn_00298cf8(s32);
extern s32 av1_fn_002ae118(s32);
extern s32 av1_fn_002ae318(s32, s32);
extern s32 av1_fn_002ae948(s32, s32);
extern s32 av1_fn_003821d0();

void func_002AE948(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
(void)v0;
(void)v1;
(void)s0;
(void)s1;
(void)s2;
(void)a0;
(void)a1;
s0 = a1;
s1 = a0;
{ int c6 = (s0 == 0);
if (c6) goto L_002ae9c8; }
a0 = s0;
v0 = av1_fn_002ae118(a0);
v1 = v0;
{ int c11 = (v1 == 0);
if (c11) {  goto L_002aea70; } }
v0 = *(u8 *)PS2_PTR(v1 + 2323);
{ int c14 = (v0 != 0);
if (c14) {  goto L_002aea70; } }
v0 = *(s32 *)PS2_PTR(v1 + 2256);
{ int c17 = (v0 == 0);
a1 = s0;
if (c17) goto L_002aea6c; }
a0 = s1;
v0 = av1_fn_002ae318(a0, a1);
s0 = v0;
{ int c22 = (s0 == 0);
if (c22) {  goto L_002aea70; } }
a0 = s0;
v0 = av1_fn_00298cf8(a0);
v1 = *(s32 *)PS2_PTR(s0 + 20);
v0 = (s32)0x7fff0000U;
v0 = v0 | 0xffff;
v1 = v1 & v0;
{ int c30 = (0 == 0);
*(s32 *)PS2_PTR(s0 + 20) = v1;
if (c30) goto L_002aea6c; }
L_002ae9c8:;
v0 = (s32)0x440000U;
a1 = v0;
v0 = v0 + 3888;
s0 = *(s32 *)PS2_PTR(v0 + 16);
{ int c36 = (s0 == 0);
v0 = a1 + 3888;
if (c36) goto L_002aea14; }
a0 = (s32)0xefff0000U;
a0 = a0 | 0xffff;
v1 = *(s32 *)PS2_PTR(s0 + 2256);
L_002ae9f0:;
{ int c42 = (v1 == 0);
if (c42) { s0 = *(s32 *)PS2_PTR(s0 + 0); goto L_002aea08; } }
v0 = *(s32 *)PS2_PTR(v1 + 20);
v0 = v0 & a0;
*(s32 *)PS2_PTR(v1 + 20) = v0;
s0 = *(s32 *)PS2_PTR(s0 + 0);
L_002aea08:;
{ int c48 = (s0 != 0);
if (c48) { v1 = *(s32 *)PS2_PTR(s0 + 2256); goto L_002ae9f0; } }
v0 = a1 + 3888;
L_002aea14:;
s0 = *(s32 *)PS2_PTR(v0 + 16);
{ int c52 = (s0 == 0);
s2 = (s32)0x10000000U;
if (c52) goto L_002aea6c; }
v0 = *(s32 *)PS2_PTR(s0 + 2256);
L_002aea28:;
{ int c56 = (v0 == 0);
if (c56) { s0 = *(s32 *)PS2_PTR(s0 + 0); goto L_002aea64; } }
v0 = *(s32 *)PS2_PTR(v0 + 20);
v0 = v0 >> 28;
v0 = v0 & 0x1;
{ int c61 = (v0 != 0);
if (c61) { s0 = *(s32 *)PS2_PTR(s0 + 0); goto L_002aea64; } }
a1 = *(s32 *)PS2_PTR(s0 + 4);
a0 = s1;
v0 = av1_fn_002ae948(a0, a1);
v1 = *(s32 *)PS2_PTR(s0 + 2256);
v0 = *(s32 *)PS2_PTR(v1 + 20);
v0 = v0 | s2;
*(s32 *)PS2_PTR(v1 + 20) = v0;
s0 = *(s32 *)PS2_PTR(s0 + 0);
L_002aea64:;
{ int c71 = (s0 != 0);
if (c71) { v0 = *(s32 *)PS2_PTR(s0 + 2256); goto L_002aea28; } }
L_002aea6c:;
L_002aea70:;
return;
}
