#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d098(s32, s32);
extern s32 av1_fn_0021d208(s32);
extern s32 av1_fn_0021d2b8();
extern s32 av1_fn_0021d348(s32);
extern s32 av1_fn_0022ee80(s32, s32);
extern s32 av1_fn_00245d18(s32, s32);
extern s32 av1_fn_0024b600(s32, s32);
extern s32 av1_fn_0028b3c0(s32);
extern s32 av1_fn_0028b3e0(s32, s32);
extern s32 av1_fn_002bdf98(s32, s32, s32);
extern s32 av1_fn_002be098();
extern s32 av1_fn_002c2848(s32, s32);
extern s32 av1_fn_002c6370(s32, s32, s32);
extern s32 av1_fn_002c6c60(s32, s32);
extern s32 av1_fn_002c6c90(s32, s32);
extern s32 av1_fn_002c6d70(s32, s32);
extern s32 av1_fn_002c6d98(s32, s32, s32);
extern s32 av1_fn_002d8620(s32);
extern s32 av1_fn_002f4aa8(s32);
extern s32 av1_fn_002f4e68(s32, s32);
extern s32 av1_fn_002f4ea8(s32, s32);
extern s32 av1_fn_002f4f10(s32, s32, s32, s32);
extern s32 av1_fn_00353ce0(s32);
extern s32 av1_fn_00353ce8(s32);
extern s32 av1_fn_00353e68(s32);
extern s32 av1_fn_00380d34(s32, s32, s32, s32);
extern s32 av1_fn_00380e38(s32, s32, s32);
extern s32 av1_fn_00381438(s32);
extern s32 av1_fn_003821d0(s32, s32);
extern s32 av1_fn_00385298(s32, s32);
extern u8 av1_g_0040eea0[];
extern u8 av1_g_0040eed0[];
extern u8 av1_g_00413d60[];
extern u8 av1_g_00413d98[];

void func_002F4B50(s32 a0, s32 a1, s32 a2) {
s32 v0 = 0;
s32 v1 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
s32 s5 = 0;
s32 s6 = 0;
s32 s7 = 0;
s32 fp = 0;
ps2_u128 q30 = PS2_U128_ZERO;
ps2_u128 stk_[26]; u8 *stk = (u8 *)stk_;
(void)v0;
(void)v1;
(void)a3;
(void)t0;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)s5;
(void)s6;
(void)s7;
(void)fp;
(void)q30;
(void)a0;
(void)a1;
(void)a2;
s0 = a2;
s2 = a0;
*(ps2_u128 *)PS2_PTR(PS2_ADDR(stk + 416)) = q30;
v0 = *(s32 *)PS2_PTR(s2 + 12);
{ int c14 = (v0 == 0);
s7 = a1;
if (c14) goto L_002f4ba4; }
a0 = (s32)0x410000U;
a0 = PS2_ADDR(av1_g_00413d60);
v0 = av1_fn_002d8620(a0);
{ int c19 = (0 == 0);
if (c19) goto L_002f4e38; }
L_002f4ba4:;
{ int c21 = (s0 == 0);
a1 = (s32)0x410000U;
if (c21) goto L_002f4bb8; }
v0 = *(s8 *)PS2_PTR(s0 + 0);
{ int c24 = (v0 != 0);
if (c24) goto L_002f4bcc; }
L_002f4bb8:;
a0 = PS2_ADDR(stk);
a1 = PS2_ADDR(av1_g_00413d98);
v0 = av1_fn_003821d0(a0, a1);
a0 = PS2_ADDR(stk);
v0 = av1_fn_002d8620(a0);
L_002f4bcc:;
{ int c31 = (s7 == 0);
s5 = 0;
if (c31) goto L_002f4be0; }
a0 = s7;
v0 = av1_fn_0028b3c0(a0);
s5 = v0;
L_002f4be0:;
a0 = PS2_ADDR(stk + 384);
a1 = s0;
fp = a0;
s6 = s5;
v0 = av1_fn_002c6c60(a0, a1);
v0 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 384));
{ int c42 = (v0 == 0);
if (c42) goto L_002f4c5c; }
{ int c44 = (0 == 0);
s3 = PS2_ADDR(stk + 128);
if (c44) goto L_002f4c44; }
L_002f4c08:;
a1 = s3;
v0 = av1_fn_002f4e68(a0, a1);
s1 = 0;
s4 = s6 + 1;
L_002f4c18:;
s0 = s1 < s5;
{ int c51 = (s0 == 0);
a0 = s7;
if (c51) goto L_002f4c40; }
a1 = s1;
v0 = av1_fn_0028b3e0(a0, a1);
a1 = v0;
a0 = s3;
v0 = av1_fn_00385298(a0, a1);
{ int c58 = (v0 != 0);
if (c58) { s1 = s1 + 1; goto L_002f4c18; } }
L_002f4c40:;
if (s0 == 0) s6 = s4;
L_002f4c44:;
a0 = fp;
a1 = s3;
a2 = 256;
v0 = av1_fn_002c6d98(a0, a1, a2);
{ int c65 = (v0 > 0);
a0 = s2;
if (c65) goto L_002f4c08; }
L_002f4c5c:;
{ int c67 = (s6 <= 0);
a0 = 12;
if (c67) goto L_002f4d60; }
v0 = av1_fn_0021d208(a0);
{ int c71 = (v0 == 0);
*(s32 *)PS2_PTR(s2 + 12) = v0;
if (c71) goto L_002f4d60; }
*(s32 *)PS2_PTR(s2 + 0) = 0;
{ int c74 = (s5 <= 0);
*(s32 *)PS2_PTR(s2 + 8) = 0;
if (c74) goto L_002f4cdc; }
a1 = *(s32 *)PS2_PTR(s2 + 0);
L_002f4c88:;
a0 = s7;
v0 = av1_fn_0028b3e0(a0, a1);
s0 = v0;
v0 = *(s32 *)PS2_PTR(s2 + 0);
v0 = v0 < s6;
{ int c83 = (v0 == 0);
if (c83) goto L_002f4d58; }
a0 = s0;
v0 = av1_fn_00381438(a0);
a1 = s0;
a2 = v0;
a0 = s2;
a3 = 1;
t0 = 2;
v0 = av1_fn_002f4f10(a0, a1, a2, a3);
{ int c93 = (v0 == 0);
if (c93) goto L_002f4d58; }
v0 = *(s32 *)PS2_PTR(s2 + 0);
v0 = v0 < s5;
{ int c97 = (v0 != 0);
if (c97) { a1 = *(s32 *)PS2_PTR(s2 + 0); goto L_002f4c88; } }
L_002f4cdc:;
v0 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 384));
{ int c100 = (v0 == 0);
a0 = fp;
if (c100) goto L_002f4e2c; }
a0 = fp;
v0 = av1_fn_002c6d70(a0, a1);
{ int c104 = (0 == 0);
s3 = PS2_ADDR(stk + 128);
if (c104) goto L_002f4e0c; }
L_002f4cf8:;
a1 = s3;
v0 = av1_fn_002f4e68(a0, a1);
a1 = v0;
a0 = s2;
v0 = av1_fn_002f4ea8(a0, a1);
a0 = s2;
s0 = v0;
a1 = s3;
a2 = -1;
v0 = av1_fn_002c6370(a0, a1, a2);
a0 = v0;
{ int c117 = (a0 >= 0);
if (c117) goto L_002f4d74; }
v0 = *(s32 *)PS2_PTR(s2 + 0);
v0 = v0 < s6;
{ int c121 = (v0 == 0);
a2 = s1;
if (c121) goto L_002f4d58; }
t0 = s0;
a0 = s2;
a1 = s3;
a3 = 0;
v0 = av1_fn_002f4f10(a0, a1, a2, a3);
{ int c128 = (v0 != 0);
a0 = fp;
if (c128) goto L_002f4e10; }
L_002f4d58:;
a0 = s2;
v0 = av1_fn_002f4aa8(a0);
L_002f4d60:;
a0 = fp;
a1 = 2;
v0 = av1_fn_002c6c90(a0, a1);
{ int c135 = (0 == 0);
if (c135) goto L_002f4e38; }
L_002f4d74:;
{ int c137 = (s0 != 0);
v0 = 1;
if (c137) goto L_002f4dc4; }
v1 = 12;
v0 = *(s32 *)PS2_PTR(s2 + 12);
v0 = a1 + v0;
v1 = *(u8 *)PS2_PTR(v0 + 8);
{ int c144 = (v1 == 0);
if (c144) { v0 = *(s32 *)PS2_PTR(s2 + 12); goto L_002f4da8; } }
v0 = *(s32 *)PS2_PTR(s2 + 8);
v0 = v0 + -1;
*(s32 *)PS2_PTR(s2 + 8) = v0;
v0 = *(s32 *)PS2_PTR(s2 + 12);
L_002f4da8:;
a0 = 1;
v0 = a1 + v0;
*(s8 *)PS2_PTR(v0 + 8) = 0;
v1 = *(s32 *)PS2_PTR(s2 + 12);
v1 = a1 + v1;
{ int c155 = (0 == 0);
*(s8 *)PS2_PTR(v1 + 9) = a0;
if (c155) goto L_002f4e0c; }
L_002f4dc4:;
{ int c157 = (s0 != v0);
if (c157) { a0 = fp; goto L_002f4e10; } }
v1 = 12;
v0 = *(s32 *)PS2_PTR(s2 + 12);
v0 = a0 + v0;
v1 = *(u8 *)PS2_PTR(v0 + 8);
{ int c164 = (v1 != 0);
if (c164) { v0 = *(s32 *)PS2_PTR(s2 + 12); goto L_002f4df8; } }
v0 = *(s32 *)PS2_PTR(s2 + 8);
v0 = v0 + 1;
*(s32 *)PS2_PTR(s2 + 8) = v0;
v0 = *(s32 *)PS2_PTR(s2 + 12);
L_002f4df8:;
v0 = a0 + v0;
*(s8 *)PS2_PTR(v0 + 8) = s0;
v1 = *(s32 *)PS2_PTR(s2 + 12);
v1 = a0 + v1;
*(s8 *)PS2_PTR(v1 + 9) = s0;
L_002f4e0c:;
a0 = fp;
L_002f4e10:;
a1 = s3;
a2 = 256;
v0 = av1_fn_002c6d98(a0, a1, a2);
s1 = v0;
{ int c180 = (s1 > 0);
a0 = s2;
if (c180) goto L_002f4cf8; }
a0 = fp;
L_002f4e2c:;
a1 = 2;
v0 = av1_fn_002c6c90(a0, a1);
L_002f4e38:;
q30 = *(ps2_u128 *)PS2_PTR(PS2_ADDR(stk + 416));
return;
}
