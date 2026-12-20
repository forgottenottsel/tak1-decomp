#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d098(s32);
extern s32 av1_fn_0021d2b8(s32);
extern s32 av1_fn_0021d348(s32);
extern s32 av1_fn_002b4460(s32);
extern s32 av1_fn_002b44f0(s32);
extern s32 av1_fn_002b5280(s32, s32);
extern s32 av1_fn_00380e38(s32, s32, s32);
extern u8 av1_g_00441550[];

void func_002B41A0(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
(void)v0;
(void)v1;
(void)a1;
(void)a2;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)a0;
a0 = 0;
v0 = av1_fn_002b44f0(a0);
a0 = 0;
v0 = av1_fn_002b4460(a0);
v0 = (s32)0x440000U;
s4 = v0;
v0 = PS2_ADDR(av1_g_00441550);
s1 = *(s32 *)PS2_PTR(v0 + 40);
{ int c15 = (s1 == 0);
s0 = s4 + 5456;
if (c15) goto L_002b435c; }
v0 = *(s32 *)PS2_PTR(s1 + 0);
{ int c18 = (v0 == 0);
s3 = s1 + 16;
if (c18) goto L_002b425c; }
s0 = *(s32 *)PS2_PTR(s1 + 0);
L_002b41f8:;
v1 = *(s32 *)PS2_PTR(s1 + 4);
v0 = *(s32 *)PS2_PTR(s0 + 4);
{ int c24 = (v1 != s0);
*(s32 *)PS2_PTR(s1 + 0) = v0;
if (c24) goto L_002b4214; }
v0 = *(s32 *)PS2_PTR(s0 + 0);
{ int c27 = (0 == 0);
*(s32 *)PS2_PTR(s1 + 4) = v0;
if (c27) goto L_002b4220; }
L_002b4214:;
v1 = *(s32 *)PS2_PTR(s0 + 4);
v0 = *(s32 *)PS2_PTR(s0 + 0);
*(s32 *)PS2_PTR(v1 + 0) = v0;
L_002b4220:;
*(s32 *)PS2_PTR(s0 + 0) = 0;
*(s32 *)PS2_PTR(s0 + 4) = 0;
v0 = *(s32 *)PS2_PTR(s1 + 12);
v0 = v0 + -1;
{ int c36 = (s0 == 0);
*(s32 *)PS2_PTR(s1 + 12) = v0;
if (c36) goto L_002b4250; }
a0 = s0;
a1 = 2;
v0 = av1_fn_002b5280(a0, a1);
v0 = *(s32 *)PS2_PTR(s1 + 16);
*(s32 *)PS2_PTR(s0 + 0) = v0;
*(s32 *)PS2_PTR(s1 + 16) = s0;
L_002b4250:;
v0 = *(s32 *)PS2_PTR(s1 + 0);
{ int c45 = (v0 != 0);
if (c45) { s0 = *(s32 *)PS2_PTR(s1 + 0); goto L_002b41f8; } }
L_002b425c:;
v0 = *(s32 *)PS2_PTR(s3 + 8);
{ int c48 = (v0 == 0);
if (c48) { v0 = *(u8 *)PS2_PTR(s1 + 8); goto L_002b42d4; } }
s2 = *(s32 *)PS2_PTR(v0 + 4);
{ int c51 = (s2 <= 0);
s0 = 0;
if (c51) goto L_002b42a4; }
v0 = *(s32 *)PS2_PTR(s3 + 8);
L_002b4278:;
a0 = s0 << 2;
v1 = *(s32 *)PS2_PTR(v0 + 0);
v1 = v1 + a0;
a0 = *(s32 *)PS2_PTR(v1 + 0);
{ int c58 = (a0 == 0);
s0 = s0 + 1;
if (c58) goto L_002b4298; }
v0 = av1_fn_0021d348(a0);
L_002b4298:;
v0 = s0 < s2;
{ int c63 = (v0 != 0);
if (c63) { v0 = *(s32 *)PS2_PTR(s3 + 8); goto L_002b4278; } }
L_002b42a4:;
s0 = *(s32 *)PS2_PTR(s3 + 8);
{ int c66 = (s0 == 0);
if (c66) { *(s32 *)PS2_PTR(s3 + 8) = 0; goto L_002b42d0; } }
a0 = *(s32 *)PS2_PTR(s0 + 0);
{ int c69 = (a0 == 0);
if (c69) goto L_002b42c4; }
v0 = av1_fn_0021d2b8(a0);
L_002b42c4:;
a0 = s0;
v0 = av1_fn_0021d2b8(a0);
*(s32 *)PS2_PTR(s3 + 8) = 0;
L_002b42d0:;
v0 = *(u8 *)PS2_PTR(s1 + 8);
L_002b42d4:;
{ int c77 = (v0 == 0);
if (c77) goto L_002b4350; }
v0 = *(s32 *)PS2_PTR(s1 + 0);
{ int c80 = (v0 == 0);
if (c80) goto L_002b4350; }
L_002b42e8:;
a0 = *(s32 *)PS2_PTR(s1 + 0);
v1 = *(s32 *)PS2_PTR(s1 + 4);
v0 = *(s32 *)PS2_PTR(a0 + 4);
{ int c85 = (v1 != a0);
*(s32 *)PS2_PTR(s1 + 0) = v0;
if (c85) goto L_002b4308; }
v0 = *(s32 *)PS2_PTR(a0 + 0);
{ int c88 = (0 == 0);
*(s32 *)PS2_PTR(s1 + 4) = v0;
if (c88) goto L_002b4314; }
L_002b4308:;
v1 = *(s32 *)PS2_PTR(a0 + 4);
v0 = *(s32 *)PS2_PTR(a0 + 0);
*(s32 *)PS2_PTR(v1 + 0) = v0;
L_002b4314:;
v0 = *(u8 *)PS2_PTR(s1 + 8);
{ int c94 = (v0 == 0);
if (c94) { *(s32 *)PS2_PTR(a0 + 4) = 0; goto L_002b4338; } }
{ int c96 = (a0 == 0);
if (c96) { v0 = *(s32 *)PS2_PTR(s1 + 12); goto L_002b4340; } }
a1 = 3;
v0 = av1_fn_002b5280(a0, a1);
{ int c100 = (0 == 0);
v0 = *(s32 *)PS2_PTR(s1 + 12);
if (c100) goto L_002b4340; }
L_002b4338:;
*(s32 *)PS2_PTR(a0 + 0) = 0;
v0 = *(s32 *)PS2_PTR(s1 + 12);
L_002b4340:;
v1 = *(s32 *)PS2_PTR(s1 + 0);
v0 = v0 + -1;
{ int c106 = (v1 != 0);
*(s32 *)PS2_PTR(s1 + 12) = v0;
if (c106) goto L_002b42e8; }
L_002b4350:;
a0 = s1;
v0 = av1_fn_0021d2b8(a0);
s0 = s4 + 5456;
L_002b435c:;
a0 = *(s32 *)PS2_PTR(s0 + 24);
{ int c112 = (a0 == 0);
*(s32 *)PS2_PTR(s0 + 40) = 0;
if (c112) goto L_002b4370; }
v0 = av1_fn_0021d098(a0);
L_002b4370:;
a0 = s0;
a1 = 0;
a2 = 168;
v0 = av1_fn_00380e38(a0, a1, a2);
return;
}
