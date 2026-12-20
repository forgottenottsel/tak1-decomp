#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00288208(s32, s32, s32, f32, f32);
extern s32 av1_fn_00288340(s32);
extern s32 av1_fn_0032b900(void);
extern s32 av1_fn_0032ee80(void);
extern u8 av1_g_00426dd8[];

s32 func_0019E938(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
int fcc = 0; (void)fcc;
(void)v0;
(void)v1;
(void)f0;
(void)f1;
(void)a0;
f1 = 0.0f;
f0 = *(f32 *)PS2_PTR(a0 + 1428);
if ((f1 < f0)) { v0 = *(u8 *)PS2_PTR(a0 + 645); goto L_0019e9a0; }
fcc = f1 < f0;
f0 = *(f32 *)PS2_PTR(a0 + 1380);
if ((f1 < f0)) { v0 = *(u8 *)PS2_PTR(a0 + 645); goto L_0019e9a0; }
v0 = *(s32 *)PS2_PTR(a0 + 1452);
v1 = v0;
v0 = v0 & 0x40;
if (v0 == 0) { v0 = (s32)0x10000U; goto L_0019e990; }
v0 = (s32)0x10000U;
v0 = *(u8 *)PS2_PTR(a0 + 1443);
if (v0 != 0) { v0 = *(u8 *)PS2_PTR(a0 + 645); goto L_0019e9a0; }
v0 = (s32)0x10000U;
L_0019e990:;
{ s32 t_32 = v1 & v0; v0 = t_32; }
{ int c23 = (v0 == 0);
if (c23) goto L_0019e9bc; }
v0 = *(u8 *)PS2_PTR(a0 + 645);
L_0019e9a0:;
{ int c26 = (v0 != 0);
if (c26) goto L_0019e9c8; }
v0 = 1;
*(s8 *)PS2_PTR(a0 + 646) = v0;
v0 = av1_fn_0032ee80();
{ int c31 = (0 == 0);
if (c31) goto L_0019e9c8; }
L_0019e9bc:;
v0 = av1_fn_0032b900();
L_0019e9c8:;
return v0;
return 0;
}
void func_001A4C58(s32 a0) {
s32 a1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 at = 0;
s32 v1 = 0;
u64 d2 = 0;
f32 f0 = 0.0f;
(void)a1;
(void)a2;
(void)a3;
(void)at;
(void)v1;
(void)d2;
(void)f0;
(void)a0;
d2 = *(u64 *)PS2_PTR(a0 + 224);
v1 = -2;
a1 = 1;
a3 = -3;
d2 = d2 & (u64)(s64)v1;
at = (s32)0x3f000000U;
f0 = 0.5f;
d2 = d2 | (u64)(s64)a1;
a2 = -5;
d2 = d2 & (u64)(s64)a3;
*(f32 *)PS2_PTR(a0 + 116) = f0;
d2 = d2 & (u64)(s64)a2;
*(s32 *)PS2_PTR(a0 + 132) = 0;
*(u64 *)PS2_PTR(a0 + 224) = d2;
*(s32 *)PS2_PTR(a0 + 120) = 0;
*(s32 *)PS2_PTR(a0 + 136) = 0;
return;
}
void func_001F5850(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a1_1 = 0;
s32 a2_1 = 0;
s32 at = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
f32 f12 = 0.0f;
f32 f13 = 0.0f;
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a1_1;
(void)a2_1;
(void)at;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)f0;
(void)f12;
(void)f13;
(void)a0;
s0 = a0;
v1 = *(s32 *)PS2_PTR(s0 + 220);
v0 = v1 & 0x4;
{ int c6 = (v0 == 0);
if (c6) goto L_001f58b4; }
if ((v1 & 0x200) != 0) {  goto L_001f58b8; }
a0_1 = *(s32 *)PS2_PTR(s0 + 228);
{ int c11 = (a0_1 == 0);
if (c11) goto L_001f5894; }
v0_2 = av1_fn_00288340(a0_1);
if (v0_2 != 0) {  goto L_001f58b8; }
L_001f5894:;
at = (s32)0x3f800000U;
f12 = 1.0f;
a0_2 = (s32)0x420000U;
a1_1 = *(s32 *)PS2_PTR(s0 + 0);
a0_3 = PS2_ADDR(av1_g_00426dd8);
a2_1 = s0 + 228;
f13 = f12;
v0 = av1_fn_00288208(a0_3, a1_1, a2_1, f12, f13);
L_001f58b4:;
L_001f58b8:;
return;
}
s32 func_002DB1C0(s32 a0, s32 a1) {
s32 v0 = 0;
(void)v0;
(void)a0;
(void)a1;
v0 = (u32)a1 < (u32)2;
if (v0 == 0) { v0 = a1 << 2; goto L_002db1d8; }
v0 = a1 << 2;
{ s32 t_13 = a0 + v0; v0 = t_13; }
v0 = *(s32 *)PS2_PTR(v0 + 8);
return v0;
L_002db1d8:;
v0 = 0;
return v0;
return 0;
}
