#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001be1d8(s32, s32, s32, s32);
extern s32 av1_fn_001c19a0(s32, s32, s32, s32, s32, s32);
extern s32 av1_fn_0030d218(void);
extern u8 av1_g_004262f0[];

void func_0018EE88(s32 a0, s32 a1) {
s32 a0_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
f32 f0 = 0.0f;
(void)a0_1;
(void)s0;
(void)s1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)v1_1;
(void)f0;
(void)a0;
(void)a1;
s0 = a1;
s1 = a0;
v0 = av1_fn_0030d218();
{ int c7 = (s0 == 0);
if (c7) { f0 = *(f32 *)PS2_PTR(s1 + 1376); goto L_0018eeb4; } }
*(s32 *)PS2_PTR(s1 + 1416) = 0;
if (0 == 0) goto L_0018eed4;
L_0018eeb4:;
v1 = (s32)0xfeff0000U;
a0_1 = *(s32 *)PS2_PTR(s1 + 164);
*(f32 *)PS2_PTR(s1 + 1416) = f0;
v1_1 = v1 | 0xffff;
*(s8 *)PS2_PTR(s1 + 1384) = 0;
v0_1 = *(s32 *)PS2_PTR(a0_1 + 260);
v0_2 = v0_1 & v1_1;
*(s32 *)PS2_PTR(a0_1 + 260) = v0_2;
L_0018eed4:;
return;
}
void func_001D3EB8(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a1 = 0;
s32 a1_1 = 0;
s32 a1_2 = 0;
s32 a2 = 0;
s32 a2_1 = 0;
s32 a3 = 0;
s32 a3_1 = 0;
s32 s0 = 0;
s32 t0 = 0;
s32 t1 = 0;
s32 v0 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_5 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
(void)a0_1;
(void)a0_2;
(void)a1;
(void)a1_1;
(void)a1_2;
(void)a2;
(void)a2_1;
(void)a3;
(void)a3_1;
(void)s0;
(void)t0;
(void)t1;
(void)v0;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_5;
(void)v1;
(void)v1_1;
(void)f0;
(void)f1;
(void)a0;
s0 = a0;
v0 = *(s32 *)PS2_PTR(s0 + 156);
v1 = *(u8 *)PS2_PTR(v0 + 4076);
{ int c6 = (v1 == 0);
a1 = 768;
if (c6) goto L_001d3f3c; }
a0_1 = *(s32 *)PS2_PTR(s0 + 0);
a2 = 0;
a3 = 0;
t0 = 0;
t1 = 1;
v0 = av1_fn_001c19a0(a0_1, a1, a2, a3, t0, t1);
a0_2 = *(s32 *)PS2_PTR(s0 + 0);
v0_2 = *(s32 *)PS2_PTR(s0 + 156);
v0_3 = v0_2 + 232;
f0 = *(f32 *)PS2_PTR(v0_3 + 524);
*(f32 *)PS2_PTR(s0 + 344) = f0;
*(f32 *)PS2_PTR(s0 + 336) = f0;
*(f32 *)PS2_PTR(s0 + 340) = f0;
f1 = *(f32 *)PS2_PTR(v0_3 + 544);
*(f32 *)PS2_PTR(s0 + 356) = f1;
v1_1 = *(s32 *)PS2_PTR(a0_2 + 15944);
v0_4 = *(s32 *)PS2_PTR(v1_1 + 800);
v0_5 = v0_4 ^ 0x14;
{ int c26 = (v0_5 != 0);
if (c26) goto L_001d3f40; }
a1_1 = (s32)0x420000U;
a2_1 = 1;
a1_2 = PS2_ADDR(av1_g_004262f0);
a3_1 = 0;
v0 = av1_fn_001be1d8(a0_2, a1_2, a2_1, a3_1);
L_001d3f3c:;
L_001d3f40:;
return;
}
s32 func_001DDC98(s32 a0) {
s32 a1 = 0;
s32 a2 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v1 = 0;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)a1;
(void)a2;
(void)s0;
(void)v0;
(void)v1;
(void)a0;
s0 = a0;
a0 = s0 + 16;
*(s32 *)PS2_PTR(s0 + 336) = 0;
*(s32 *)PS2_PTR(s0 + 340) = a0;
*(s32 *)PS2_PTR(s0 + 344) = a0;
v0 = *(s32 *)PS2_PTR(a0 + 4);
v1 = *(s16 *)PS2_PTR(v0 + 48);
a1 = *(s32 *)PS2_PTR(v0 + 52);
a0 = a0 + v1;
v0 = PS2_CALLFN(s32, (s32), a1)(a0);
v1 = *(s32 *)PS2_PTR(s0 + 0);
a1 = PS2_ADDR(stk);
a2 = *(s32 *)PS2_PTR(v1 + 1052);
v0 = *(s32 *)PS2_PTR(a2 + 4);
a0 = *(s16 *)PS2_PTR(v0 + 16);
v1 = *(s32 *)PS2_PTR(v0 + 20);
{ s32 t_34 = a2 + a0; a0 = t_34; }
v0 = PS2_CALLFN(s32, (s32, s32, s32), v1)(a0, a1, a2);
a1 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 0));
{ int c22 = (a1 == 0);
if (c22) { v0 = *(s32 *)PS2_PTR(s0 + 0); goto L_001ddd18; } }
v1 = *(s32 *)PS2_PTR(a1 + 0);
a0 = *(s16 *)PS2_PTR(v1 + 48);
v0 = *(s32 *)PS2_PTR(v1 + 52);
{ s32 t_42 = a1 + a0; a0 = t_42; }
v0 = PS2_CALLFN(s32, (s32, s32), v0)(a0, a1);
v1 = *(s32 *)PS2_PTR(s0 + 0);
*(s32 *)PS2_PTR(v1 + 40) = v0;
if (0 == 0) goto L_001ddd1c;
L_001ddd18:;
*(s32 *)PS2_PTR(v0 + 40) = 0;
L_001ddd1c:;
v0 = *(s32 *)PS2_PTR(s0 + 340);
return v0;
return 0;
}
s32 func_001FE190(s32 a0, s32 a1, s32 a2) {
s32 a3 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v1 = 0;
(void)a3;
(void)s0;
(void)v0;
(void)v1;
(void)a0;
(void)a1;
(void)a2;
s0 = a0;
a3 = *(s32 *)PS2_PTR(s0 + 0);
v1 = *(s32 *)PS2_PTR(a3 + 16);
a0 = *(s16 *)PS2_PTR(v1 + 40);
v0 = *(s32 *)PS2_PTR(v1 + 44);
{ s32 t_22 = a3 + a0; a0 = t_22; }
v0 = PS2_CALLFN(s32, (s32, s32, s32, s32), v0)(a0, a1, a2, a3);
a0 = v0;
v0 = 0;
if (a0 < 0) goto L_001fe1d4;
v0 = 40;
v1 = *(s32 *)PS2_PTR(s0 + 44);
v0 = a0 * v0;
{ s32 t_30 = v1 + v0; v0 = t_30; }
L_001fe1d4:;
return v0;
return 0;
}
s32 func_002FD680(s32 a0, s32 a1, s32 a2) {
s32 a3 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v1 = 0;
(void)a3;
(void)s0;
(void)v0;
(void)v1;
(void)a0;
(void)a1;
(void)a2;
s0 = a0;
a3 = *(s32 *)PS2_PTR(s0 + 0);
v1 = *(s32 *)PS2_PTR(a3 + 16);
a0 = *(s16 *)PS2_PTR(v1 + 40);
v0 = *(s32 *)PS2_PTR(v1 + 44);
{ s32 t_22 = a3 + a0; a0 = t_22; }
v0 = PS2_CALLFN(s32, (s32, s32, s32, s32), v0)(a0, a1, a2, a3);
a0 = v0;
v0 = 0;
if (a0 < 0) goto L_002fd6c4;
v0 = 12;
v1 = *(s32 *)PS2_PTR(s0 + 44);
v0 = a0 * v0;
{ s32 t_30 = v1 + v0; v0 = t_30; }
L_002fd6c4:;
return v0;
return 0;
}
