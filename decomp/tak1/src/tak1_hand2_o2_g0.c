#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001f56d0(s32);
extern s32 av1_fn_001f5710();
extern s32 av1_fn_002c3a80(s32, s32, s32, s32, s32);
extern u8 av1_g_004442a8[];
extern void av1_fn_001f2348(s32, f32, f32, f32);
extern void av1_fn_003402f0(s32, f32, f32);

void func_001DDD30(s32 a0) {
    s32 o = *(s32 *)PS2_PTR(a0 + 40);
    if (o != 0) {
        s32 vt = *(s32 *)PS2_PTR(o + 48);
        s32 fn = *(s32 *)PS2_PTR(vt + 396);
        PS2_CALLFN(void, (s32, s32), fn)(o + *(s16 *)PS2_PTR(vt + 392), *(s32 *)PS2_PTR(a0));
        *(s32 *)PS2_PTR(a0 + 40) = 0;
    }
    *(u32 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 164) + 260) &= 0xfffffdffU;
    *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 40) = 0;
}
void func_001F2B50(s32 a0, f32 x, f32 y) {
    s32 k = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 15944) + 800);
    if ((k ^ 32) == 0) {
        av1_fn_001f2348(a0, x, y, 4.5f);
    } else if ((k ^ 33) == 0) {
        av1_fn_001f2348(a0, x, y, 5.5f);
    } else {
        av1_fn_001f2348(a0, x, y, 5.0f);
    }
}
void func_001F5450(s32 a0, s32 a1, s32 a2) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a0_4 = 0;
s32 a0_5 = 0;
s32 a1_1 = 0;
s32 a1_2 = 0;
s32 a1_3 = 0;
s32 a2_1 = 0;
s32 a3_1 = 0;
s32 s0 = 0;
s32 t0_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_7 = 0;
s32 v0_8 = 0;
s32 v0_9 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a0_4;
(void)a0_5;
(void)a1_1;
(void)a1_2;
(void)a1_3;
(void)a2_1;
(void)a3_1;
(void)s0;
(void)t0_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_7;
(void)v0_8;
(void)v0_9;
(void)v1;
(void)v1_1;
(void)a0;
(void)a1;
(void)a2;
a1_1 = a1 & 0xffff;
v0 = 34;
s0 = a0;
if (a1_1 == v0) goto L_001f54b0;
v0_1 = 44;
if (a1_1 != v0_1) {  goto L_001f5508; }
v0_2 = *(s32 *)PS2_PTR(s0 + 0);
v1 = *(s32 *)PS2_PTR(v0_2 + 17192);
if (a2 != v1) {  goto L_001f5508; }
v0_3 = *(s32 *)PS2_PTR(s0 + 220);
v0_4 = v0_3 & 0x8;
{ int c16 = (v0_4 == 0);
if (c16) goto L_001f54a0; }
v0 = av1_fn_001f5710();
L_001f54a0:;
a0_1 = s0;
v0 = av1_fn_001f56d0(a0_1);
{ int c22 = (0 == 0);
if (c22) goto L_001f5508; }
L_001f54b0:;
v0_7 = *(s32 *)PS2_PTR(s0 + 0);
v1_1 = *(s32 *)PS2_PTR(v0_7 + 17192);
if (a2 != v1_1) {  goto L_001f5508; }
v0_8 = *(s32 *)PS2_PTR(s0 + 220);
v0_9 = v0_8 & 0x8;
{ int c30 = (v0_9 == 0);
if (c30) goto L_001f54d8; }
a0_2 = s0;
v0 = av1_fn_001f5710(a0_2);
L_001f54d8:;
a0_3 = s0;
v0 = av1_fn_001f56d0(a0_3);
v0 = *(s32 *)PS2_PTR(s0 + 0);
a0_4 = (s32)0x440000U;
a1_2 = (s32)0x30000U;
a0_5 = PS2_ADDR(av1_g_004442a8);
t0_1 = *(s32 *)PS2_PTR(v0 + 17192);
a3_1 = s0;
a1_3 = a1_2 | 0x22;
a2_1 = 0;
v0 = av1_fn_002c3a80(a0_5, a1_3, a2_1, a3_1, t0_1);
L_001f5508:;
return;
}
void func_0033C5D8(s32 a0, s32 a1, f32 x, f32 y) {
    s32 vt = *(s32 *)PS2_PTR(a0 + 416);
    s32 fn = *(s32 *)PS2_PTR(vt + 1172);
    s32 r = PS2_CALLFN(s32, (s32, s32), fn)(a0 + *(s16 *)PS2_PTR(vt + 1168), a1);
    if (r != 0) {
        av1_fn_003402f0(r + 544, x, y);
    }
}
