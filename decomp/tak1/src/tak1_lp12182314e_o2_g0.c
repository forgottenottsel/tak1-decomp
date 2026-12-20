#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001be1d8(s32, s32, s32, s32);
extern s32 av1_fn_001c19a0(s32, s32, s32, s32, s32, s32);
extern s32 av1_fn_0021f688(s32, s32, s32, s32, s32, s32, s32);
extern s32 av1_fn_00288480(s32);
extern s32 av1_fn_002be8c8(s32, s32);
extern s32 av1_fn_002bf9a0(s32, f32);
extern s32 av1_fn_002c0900(s32, s32, s32);
extern s32 av1_fn_002c3920(s32, s32, s32, s32, s32);
extern s32 av1_fn_002c3a80(s32, s32, s32, s32, s32);
extern s32 av1_fn_00329fd0(s32, f32);
extern s32 av1_fn_0032efb0(s32);
extern u8 av1_g_002059f0[];
extern u8 av1_g_00423d68[];
extern u8 av1_g_00426390[];
extern u8 av1_g_004442a8[];

s32 func_001BE6E8(s32 a0, s32 a1) {
s32 a2 = 0;
s32 a3 = 0;
s32 v0 = 0;
s32 v1 = 0;
(void)a2;
(void)a3;
(void)v0;
(void)v1;
(void)a0;
(void)a1;
a3 = a0;
v0 = *(s32 *)PS2_PTR(a3 + 15944);
a0 = 2;
v1 = *(s32 *)PS2_PTR(v0 + 792);
a2 = *(s32 *)PS2_PTR(v0 + 48);
if (v1 != a0) goto L_001be70c;
v0 = a2 + 1;
v0 = (u32)v0 < (u32)2;
if (0 == 0) goto L_001be710;
L_001be70c:;
v0 = (u32)a2 < (u32)2;
L_001be710:;
v0 = v0 ^ 0x1;
v0 = v0 & 0xff;
if (v0 == 0) { v0 = *(s32 *)PS2_PTR(a3 + 164); goto L_001be738; }
v0 = *(s32 *)PS2_PTR(a3 + 164);
a0 = a1 << 2;
a1 = 1;
v0 = v0 + a0;
v1 = *(s32 *)PS2_PTR(v0 + 240);
*(s32 *)PS2_PTR(v1 + 20) = a1;
return v0;
L_001be738:;
v1 = a1 << 2;
v0 = v0 + v1;
a0 = *(s32 *)PS2_PTR(v0 + 240);
*(s32 *)PS2_PTR(a0 + 20) = 0;
return v0;
return 0;
}
void func_001D5F00(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a0_4 = 0;
s32 a0_5 = 0;
s32 a1 = 0;
s32 a1_1 = 0;
s32 a1_2 = 0;
s32 a1_3 = 0;
s32 a1_4 = 0;
s32 a1_5 = 0;
s32 a2_1 = 0;
s32 a2_2 = 0;
s32 a2_3 = 0;
s32 a3_1 = 0;
s32 a3_2 = 0;
s32 a3_3 = 0;
s32 s0 = 0;
s32 t0_1 = 0;
s32 t0_2 = 0;
s32 t1_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_6 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a0_4;
(void)a0_5;
(void)a1;
(void)a1_1;
(void)a1_2;
(void)a1_3;
(void)a1_4;
(void)a1_5;
(void)a2_1;
(void)a2_2;
(void)a2_3;
(void)a3_1;
(void)a3_2;
(void)a3_3;
(void)s0;
(void)t0_1;
(void)t0_2;
(void)t1_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_6;
(void)v1;
(void)v1_1;
(void)a0;
a1 = 1;
s0 = a0;
v0 = *(s32 *)PS2_PTR(s0 + 0);
a0_1 = *(s32 *)PS2_PTR(v0 + 164);
v0_1 = av1_fn_002be8c8(a0_1, a1);
v0_2 = v0_1 << 16;
v1 = 256;
v0_3 = v0_2 >> 16;
if (v0_3 != v1) {  goto L_001d5f98; }
a0_2 = *(s32 *)PS2_PTR(s0 + 0);
a1_1 = 512;
a2_1 = 1;
a3_1 = 1;
t0_1 = 1;
t1_1 = 1;
v0 = av1_fn_001c19a0(a0_2, a1_1, a2_1, a3_1, t0_1, t1_1);
v1_1 = *(s32 *)PS2_PTR(s0 + 156);
a0_3 = (s32)0x440000U;
a1_2 = (s32)0x20000U;
a0_4 = PS2_ADDR(av1_g_004442a8);
t0_2 = *(s32 *)PS2_PTR(v1_1 + 896);
a1_3 = a1_2 | 0x9e;
a2_2 = 0;
a3_2 = s0;
v0 = av1_fn_002c3a80(a0_4, a1_3, a2_2, a3_2, t0_2);
v0_6 = 1;
a1_4 = (s32)0x420000U;
a0_5 = *(s32 *)PS2_PTR(s0 + 0);
a1_5 = PS2_ADDR(av1_g_00426390);
*(s32 *)PS2_PTR(s0 + 324) = v0_6;
a2_3 = 1;
a3_3 = 1;
v0 = av1_fn_001be1d8(a0_5, a1_5, a2_3, a3_3);
L_001d5f98:;
return;
}
void func_001D60F8(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a0_4 = 0;
s32 a0_5 = 0;
s32 a1 = 0;
s32 a1_1 = 0;
s32 a1_2 = 0;
s32 a1_3 = 0;
s32 a1_4 = 0;
s32 a1_5 = 0;
s32 a2_1 = 0;
s32 a2_2 = 0;
s32 a2_3 = 0;
s32 a3_1 = 0;
s32 a3_2 = 0;
s32 a3_3 = 0;
s32 s0 = 0;
s32 t0_1 = 0;
s32 t0_2 = 0;
s32 t1_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_6 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a0_4;
(void)a0_5;
(void)a1;
(void)a1_1;
(void)a1_2;
(void)a1_3;
(void)a1_4;
(void)a1_5;
(void)a2_1;
(void)a2_2;
(void)a2_3;
(void)a3_1;
(void)a3_2;
(void)a3_3;
(void)s0;
(void)t0_1;
(void)t0_2;
(void)t1_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_6;
(void)v1;
(void)v1_1;
(void)a0;
a1 = 1;
s0 = a0;
v0 = *(s32 *)PS2_PTR(s0 + 0);
a0_1 = *(s32 *)PS2_PTR(v0 + 164);
v0_1 = av1_fn_002be8c8(a0_1, a1);
v0_2 = v0_1 << 16;
v1 = 256;
v0_3 = v0_2 >> 16;
if (v0_3 != v1) {  goto L_001d6190; }
a0_2 = *(s32 *)PS2_PTR(s0 + 0);
a1_1 = 768;
a2_1 = 1;
a3_1 = 1;
t0_1 = 1;
t1_1 = 1;
v0 = av1_fn_001c19a0(a0_2, a1_1, a2_1, a3_1, t0_1, t1_1);
v1_1 = *(s32 *)PS2_PTR(s0 + 156);
a0_3 = (s32)0x440000U;
a1_2 = (s32)0x20000U;
a0_4 = PS2_ADDR(av1_g_004442a8);
t0_2 = *(s32 *)PS2_PTR(v1_1 + 896);
a1_3 = a1_2 | 0xa0;
a2_2 = 0;
a3_2 = s0;
v0 = av1_fn_002c3a80(a0_4, a1_3, a2_2, a3_2, t0_2);
v0_6 = 4;
a1_4 = (s32)0x420000U;
a0_5 = *(s32 *)PS2_PTR(s0 + 0);
a1_5 = PS2_ADDR(av1_g_00426390);
*(s32 *)PS2_PTR(s0 + 324) = v0_6;
a2_3 = 1;
a3_3 = 1;
v0 = av1_fn_001be1d8(a0_5, a1_5, a2_3, a3_3);
L_001d6190:;
return;
}
s32 func_001F2BC8(s32 a0) {
s32 v0 = 0;
(void)v0;
(void)a0;
v0 = 5120;
if (a0 == v0) { v0 = a0 < 5121; goto L_001f2c74; }
v0 = a0 < 5121;
if (v0 == 0) { v0 = 258; goto L_001f2c1c; }
v0 = 258;
if (a0 == v0) { v0 = a0 < 259; goto L_001f2c84; }
v0 = a0 < 259;
if (v0 == 0) { v0 = 512; goto L_001f2c04; }
v0 = 512;
v0 = 256;
if (a0 == 0) goto L_001f2c7c;
if (a0 == v0) { v0 = -1; goto L_001f2c84; }
v0 = -1;
{ int c13 = (0 == 0);
if (c13) goto L_001f2c8c; }
L_001f2c04:;
if (a0 == v0) { v0 = 768; goto L_001f2c84; }
v0 = 768;
if (a0 == v0) { v0 = -1; goto L_001f2c84; }
v0 = -1;
{ int c19 = (0 == 0);
if (c19) goto L_001f2c8c; }
L_001f2c1c:;
v0 = 8960;
if (a0 == v0) { v0 = a0 < 8961; goto L_001f2c84; }
v0 = a0 < 8961;
if (v0 == 0) { v0 = 6400; goto L_001f2c48; }
v0 = 6400;
if (a0 == v0) { v0 = 7424; goto L_001f2c84; }
v0 = 7424;
if (a0 == v0) { v0 = -1; goto L_001f2c84; }
v0 = -1;
{ int c30 = (0 == 0);
if (c30) goto L_001f2c8c; }
L_001f2c48:;
v0 = 0 | 0xf000;
if (a0 == v0) { v0 = 0 | 0xf100; goto L_001f2c64; }
v0 = 0 | 0xf100;
if (a0 == v0) { v0 = -1; goto L_001f2c6c; }
v0 = -1;
{ int c37 = (0 == 0);
if (c37) goto L_001f2c8c; }
L_001f2c64:;
v0 = 2560;
return v0;
L_001f2c6c:;
v0 = 2816;
return v0;
L_001f2c74:;
v0 = 3072;
return v0;
L_001f2c7c:;
v0 = 3328;
return v0;
L_001f2c84:;
v0 = -1;
return v0;
L_001f2c8c:;
return v0;
return 0;
}
s32 func_001F2C98(s32 a0) {
s32 v0 = 0;
(void)v0;
(void)a0;
v0 = 5120;
if (a0 == v0) { v0 = a0 < 5121; goto L_001f2d44; }
v0 = a0 < 5121;
if (v0 == 0) { v0 = 258; goto L_001f2cec; }
v0 = 258;
if (a0 == v0) { v0 = a0 < 259; goto L_001f2d54; }
v0 = a0 < 259;
if (v0 == 0) { v0 = 512; goto L_001f2cd4; }
v0 = 512;
v0 = 256;
if (a0 == 0) goto L_001f2d4c;
if (a0 == v0) { v0 = -1; goto L_001f2d54; }
v0 = -1;
{ int c13 = (0 == 0);
if (c13) goto L_001f2d5c; }
L_001f2cd4:;
if (a0 == v0) { v0 = 768; goto L_001f2d54; }
v0 = 768;
if (a0 == v0) { v0 = -1; goto L_001f2d54; }
v0 = -1;
{ int c19 = (0 == 0);
if (c19) goto L_001f2d5c; }
L_001f2cec:;
v0 = 8960;
if (a0 == v0) { v0 = a0 < 8961; goto L_001f2d54; }
v0 = a0 < 8961;
if (v0 == 0) { v0 = 6400; goto L_001f2d18; }
v0 = 6400;
if (a0 == v0) { v0 = 7424; goto L_001f2d54; }
v0 = 7424;
if (a0 == v0) { v0 = -1; goto L_001f2d54; }
v0 = -1;
{ int c30 = (0 == 0);
if (c30) goto L_001f2d5c; }
L_001f2d18:;
v0 = 0 | 0xf000;
if (a0 == v0) { v0 = 0 | 0xf100; goto L_001f2d34; }
v0 = 0 | 0xf100;
if (a0 == v0) { v0 = -1; goto L_001f2d3c; }
v0 = -1;
{ int c37 = (0 == 0);
if (c37) goto L_001f2d5c; }
L_001f2d34:;
v0 = 3072;
return v0;
L_001f2d3c:;
v0 = 3328;
return v0;
L_001f2d44:;
v0 = 3584;
return v0;
L_001f2d4c:;
v0 = 4096;
return v0;
L_001f2d54:;
v0 = -1;
return v0;
L_001f2d5c:;
return v0;
return 0;
}
void func_001F4778(s32 a0) {
s32 a1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 at = 0;
s32 s0 = 0;
s32 t0 = 0;
s32 v0 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
f32 f12 = 0.0f;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)a1;
(void)a2;
(void)a3;
(void)at;
(void)s0;
(void)t0;
(void)v0;
(void)v1;
(void)f0;
(void)f12;
(void)a0;
a2 = (s32)0x420000U;
a2 = PS2_ADDR(av1_g_00423d68);
s0 = a0;
a1 = PS2_ADDR(stk);
v1 = *(s32 *)PS2_PTR(s0 + 0);
v0 = *(s32 *)PS2_PTR(v1 + 164);
a0 = *(s32 *)PS2_PTR(v0 + 12);
v0 = av1_fn_002c0900(a0, a1, a2);
at = (s32)0x3f800000U;
f12 = 1.0f;
a0 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 0));
v0 = av1_fn_002bf9a0(a0, f12);
v0 = *(s32 *)PS2_PTR(s0 + 228);
if (v0 == 0) { v0 = *(s32 *)PS2_PTR(s0 + 0); goto L_001f47cc; }
a0 = s0 + 228;
v0 = av1_fn_00288480(a0);
v0 = *(s32 *)PS2_PTR(s0 + 0);
L_001f47cc:;
v1 = *(s32 *)PS2_PTR(v0 + 17192);
a0 = 512;
if (v1 == 0) goto L_001f48a0;
v0 = *(s32 *)PS2_PTR(s0 + 216);
*(s32 *)PS2_PTR(v1 + 384) = v0;
v1 = *(s32 *)PS2_PTR(s0 + 220);
v1 = v1 & 0x204;
if (v1 == a0) { a0 = (s32)0x440000U; goto L_001f4814; }
a0 = (s32)0x440000U;
a3 = *(s32 *)PS2_PTR(s0 + 0);
a1 = (s32)0x20000U;
a0 = PS2_ADDR(av1_g_004442a8);
v0 = *(s32 *)PS2_PTR(a3 + 17192);
a1 = a1 | 0x27;
a2 = 0;
t0 = v0 + 512;
if (v0 == 0) t0 = 0;
v0 = av1_fn_002c3920(a0, a1, a2, a3, t0);
L_001f4814:;
v0 = *(s32 *)PS2_PTR(s0 + 0);
a0 = *(s32 *)PS2_PTR(v0 + 17192);
v1 = *(u8 *)PS2_PTR(a0 + 1424);
if (v1 != 0) { v1 = *(s32 *)PS2_PTR(a0 + 164); goto L_001f484c; }
v0 = av1_fn_0032efb0(a0);
v0 = *(s32 *)PS2_PTR(s0 + 0);
f12 = 0.0f;
a0 = *(s32 *)PS2_PTR(v0 + 17192);
v0 = av1_fn_00329fd0(a0, f12);
v0 = *(s32 *)PS2_PTR(s0 + 0);
a0 = *(s32 *)PS2_PTR(v0 + 17192);
v1 = *(s32 *)PS2_PTR(a0 + 164);
L_001f484c:;
v0 = *(s32 *)PS2_PTR(v1 + 260);
v0 = v0 & 0x1200;
if (v0 != 0) { *(s32 *)PS2_PTR(a0 + 1416) = 0; goto L_001f4874; }
v0 = 1;
*(s8 *)PS2_PTR(a0 + 1383) = v0;
v1 = *(s32 *)PS2_PTR(s0 + 0);
v0 = *(s32 *)PS2_PTR(v1 + 17192);
*(s8 *)PS2_PTR(v0 + 1381) = 0;
if (0 == 0) goto L_001f48a0;
L_001f4874:;
at = (s32)0x3ca30000U;
at = at | 0xd70a;
f0 = 0.0199999996f;
v0 = *(s32 *)PS2_PTR(s0 + 0);
PS2_VU0_QMTC2(vf2, ((union { f32 f; s32 i; }){f0}).i);
v1 = *(s32 *)PS2_PTR(v0 + 17192);
PS2_VU0_LQC2(vf1, 64, v1);
PS2_VU0_VBC(add, y, x, vf2, vf2, vf1);
PS2_VU0_VBC(add, x, y, vf1, vf0, vf2);
PS2_VU0_SQC2(vf1, 64, v1);
L_001f48a0:;
v0 = *(s32 *)PS2_PTR(s0 + 0);
*(s32 *)PS2_PTR(s0 + 220) = 0;
*(s32 *)PS2_PTR(v0 + 17192) = 0;
return;
}
void func_00206008(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a0_4 = 0;
s32 a1 = 0;
s32 a1_1 = 0;
s32 a2_1 = 0;
s32 a2_2 = 0;
s32 a3_1 = 0;
s32 s0 = 0;
s32 t0_1 = 0;
s32 t1_1 = 0;
s32 t2_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_5 = 0;
s32 v0_6 = 0;
s32 v0_7 = 0;
s32 v0_8 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
s32 v1_2 = 0;
s32 v1_3 = 0;
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a0_4;
(void)a1;
(void)a1_1;
(void)a2_1;
(void)a2_2;
(void)a3_1;
(void)s0;
(void)t0_1;
(void)t1_1;
(void)t2_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_5;
(void)v0_6;
(void)v0_7;
(void)v0_8;
(void)v1;
(void)v1_1;
(void)v1_2;
(void)v1_3;
(void)a0;
s0 = a0;
v1 = *(s32 *)PS2_PTR(s0 + 0);
v0 = *(s32 *)PS2_PTR(v1 + 656);
if (v0 != 0) {  goto L_002060b0; }
a0_1 = *(s32 *)PS2_PTR(v1 + 164);
a1 = 0;
v0_1 = av1_fn_002be8c8(a0_1, a1);
v0_2 = v0_1 << 16;
v1_1 = v0_2 >> 16;
v0_3 = v1_1 < 257;
if (v0_3 != 0) {  goto L_002060b0; }
v0_4 = v1_1 < 262;
{ int c17 = (v0_4 != 0);
a0_2 = (s32)0x200000U;
if (c17) goto L_00206064; }
v0_5 = 768;
if (v1_1 != v0_5) {  goto L_002060b0; }
a0_2 = (s32)0x200000U;
L_00206064:;
a2_1 = (s32)0x1b000000U;
a0_3 = PS2_ADDR(av1_g_002059f0);
a1_1 = 0;
a2_2 = a2_1 | 0x20;
a3_1 = 1;
t0_1 = 4096;
t1_1 = 64;
t2_1 = 0;
v0_6 = av1_fn_0021f688(a0_3, a1_1, a2_2, a3_1, t0_1, t1_1, t2_1);
v1_2 = *(s32 *)PS2_PTR(s0 + 0);
*(s32 *)PS2_PTR(v1_2 + 656) = v0_6;
a0_4 = *(s32 *)PS2_PTR(v0_6 + 0);
v0_7 = *(s32 *)PS2_PTR(s0 + 0);
*(s32 *)PS2_PTR(a0_4 + 4) = v0_7;
v1_3 = *(s32 *)PS2_PTR(s0 + 0);
v0_8 = *(s32 *)PS2_PTR(v1_3 + 164);
*(s8 *)PS2_PTR(a0_4 + 8) = 0;
*(s32 *)PS2_PTR(a0_4 + 0) = v0_8;
L_002060b0:;
return;
}
