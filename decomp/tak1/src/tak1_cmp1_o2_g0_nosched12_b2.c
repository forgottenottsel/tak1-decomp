#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021a890(s32, s32, s32);
extern s32 av1_fn_0021d098(s32, s32);
extern s32 av1_fn_0021d158(s32, s32);
extern s32 av1_fn_0021d208(s32);
extern s32 av1_fn_0021d2b8();
extern s32 av1_fn_0021d348(s32);
extern s32 av1_fn_0022ee80(s32, s32);
extern s32 av1_fn_00238d98(s32, s32, s32, s32);
extern s32 av1_fn_00245d18(s32, s32);
extern s32 av1_fn_0024b600(s32, s32);
extern s32 av1_fn_00273840(s32, s32);
extern s32 av1_fn_00288480(s32, s32);
extern s32 av1_fn_0028b3c0(s32);
extern s32 av1_fn_0028b3e0(s32, s32);
extern s32 av1_fn_002aa0b8();
extern s32 av1_fn_002bdf98(s32, s32, s32);
extern s32 av1_fn_002be098();
extern s32 av1_fn_002be0f8();
extern s32 av1_fn_002be150(s32, s32, s32);
extern s32 av1_fn_002c2848(s32, s32);
extern s32 av1_fn_002c6370(s32, s32, s32);
extern s32 av1_fn_002c6c60(s32, s32);
extern s32 av1_fn_002c6c90(s32, s32);
extern s32 av1_fn_002c6d70(s32, s32);
extern s32 av1_fn_002c6d98(s32, s32, s32);
extern s32 av1_fn_002d6d20(s32, s32);
extern s32 av1_fn_002d8620(s32);
extern s32 av1_fn_002ded78(s32, s32);
extern s32 av1_fn_002ef988(s32, s32, s32);
extern s32 av1_fn_002efb90(s32, s32, s32);
extern s32 av1_fn_002f4aa8(s32);
extern s32 av1_fn_002f4e68(s32, s32);
extern s32 av1_fn_002f4ea8(s32, s32);
extern s32 av1_fn_002f4f10(s32, s32, s32, s32);
extern s32 av1_fn_0030bd08(s32, s32, s32);
extern s32 av1_fn_00349280(void);
extern s32 av1_fn_0034b8e0(s32, s32);
extern s32 av1_fn_0034dd20(s32, s32);
extern s32 av1_fn_00353ce0(s32);
extern s32 av1_fn_00353ce8(s32);
extern s32 av1_fn_00353e68(s32);
extern s32 av1_fn_00380d34(s32, s32, s32, s32);
extern s32 av1_fn_00380e38(s32, s32, s32);
extern s32 av1_fn_00381438(s32);
extern s32 av1_fn_003821d0(s32, s32);
extern s32 av1_fn_00385298(s32, s32);

void func_0017EEB8(s32 a0, s32 a1, s32 a2) {
s32 v0 = 0;
s32 v1 = 0;
s32 a3 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
s32 s5 = 0;
(void)v0;
(void)v1;
(void)a3;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)s5;
(void)a0;
(void)a1;
(void)a2;
s3 = a0;
s4 = a1;
s5 = -1;
v0 = av1_fn_002be098();
s2 = v0;
a0 = s3;
a1 = s4;
v0 = av1_fn_002be098(a0, a1);
s1 = v0;
{ int c17 = (s1 == 0);
s0 = 0;
if (c17) goto L_0017efbc; }
v0 = *(s32 *)PS2_PTR(s1 + 4);
{ int c20 = (v0 <= 0);
a2 = v0;
if (c20) goto L_0017efbc; }
v0 = *(s32 *)PS2_PTR(s1 + 0);
L_0017ef18:;
a0 = s0 << 2;
a3 = v0;
v0 = v0 + a0;
v1 = *(s32 *)PS2_PTR(v0 + 0);
{ int c28 = (s2 != v1);
if (c28) { s0 = s0 + 1; goto L_0017efb0; } }
{ int c30 = (s0 < 0);
a1 = s0;
if (c30) goto L_0017ef4c; }
v0 = s0 < a2;
{ int c33 = (v0 != 0);
if (c33) { a0 = *(s32 *)PS2_PTR(s1 + 4); goto L_0017ef54; } }
{ int c35 = (0 == 0);
v0 = 0;
if (c35) goto L_0017efa8; }
L_0017ef4c:;
a1 = a2 + -1;
a0 = *(s32 *)PS2_PTR(s1 + 4);
L_0017ef54:;
v1 = a1 + 1;
v0 = a1 << 2;
a2 = a0 - v1;
{ int c42 = (a2 <= 0);
v0 = a3 + v0;
if (c42) goto L_0017ef78; }
a0 = v0;
a2 = a2 << 2;
a1 = a0 + 4;
v0 = av1_fn_00380d34(a0, a1, a2, a3);
L_0017ef78:;
v0 = *(s32 *)PS2_PTR(s1 + 4);
v1 = *(u8 *)PS2_PTR(s1 + 16);
a0 = v0 + -1;
{ int c51 = (v1 == 0);
*(s32 *)PS2_PTR(s1 + 4) = a0;
if (c51) goto L_0017efa4; }
v0 = *(s32 *)PS2_PTR(s1 + 0);
a0 = a0 << 2;
a1 = 0;
a2 = 4;
a0 = v0 + a0;
v0 = av1_fn_00380e38(a0, a1, a2);
L_0017efa4:;
v0 = 1;
L_0017efa8:;
{ int c60 = (0 == 0);
if (v0 != 0) s5 = s0;
if (c60) goto L_0017efbc; }
L_0017efb0:;
v0 = s0 < a2;
{ int c63 = (v0 != 0);
if (c63) { v0 = *(s32 *)PS2_PTR(s1 + 0); goto L_0017ef18; } }
L_0017efbc:;
a0 = s3;
a1 = s4;
a2 = s5;
v0 = av1_fn_002bdf98(a0, a1, a2);
return;
}
