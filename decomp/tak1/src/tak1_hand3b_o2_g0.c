#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32, s32);
extern ps2_u128 av1_fn_001cdeb8(s32, s32);
extern s32 av1_fn_001cee98(s32, f32);
extern s32 av1_fn_001cf668(f32);
extern s32 av1_fn_001cf8c0(s32, f32);
extern s32 av1_fn_00268f78(s32, s32);
extern s32 av1_fn_002be150(s32, s32, void *);
extern s32 av1_fn_00363138(void *, s32, s32);
extern s32 av1_fn_00363668(void *);
extern s32 av1_fn_003636d8(void *);
extern s32 av1_fn_003811d0(s32, s32);
extern u8 av1_g_0043f9a0[];
extern u8 av1_g_00441408[];
extern void av1_fn_0021d348(s32);
extern void av1_fn_002b2e78(void);
extern void av1_fn_002b33d0(void);
extern void av1_fn_002deb70(s32, s32, f32);
extern void av1_fn_00363638(void *, s32);
extern void av1_fn_00363670(void *);
extern void av1_fn_00380e38(s32, s32, s32);
extern void av1_fn_0038131c(s32, s32);

void func_001D0448(s32 a0, f32 f12) {
s32 a1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v1 = 0;
ps2_u128 q2 = PS2_U128_ZERO;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
f32 f20 = 0.0f;
(void)a1;
(void)s0;
(void)s1;
(void)v0;
(void)v1;
(void)q2;
(void)f0;
(void)f1;
(void)f20;
(void)a0;
(void)f12;
a1 = 0;
s1 = a0;
f20 = f12;
s0 = *(s32 *)PS2_PTR(s1 + 0);
q2 = av1_fn_001cdeb8(a0, a1);
*(ps2_u128 *)PS2_PTR(s0 + 128) = q2;
v1 = 1;
v0 = *(s32 *)PS2_PTR(s1 + 4176);
a0 = s1 + 4176;
if (v0 != v1) goto L_001d04a8;
v0 = *(s32 *)PS2_PTR(a0 + 4);
a0 = s1;
if (v0 == 0) goto L_001d04a0;
f12 = f20;
v0 = av1_fn_001cee98(a0, f12);
v1 = *(s32 *)PS2_PTR(s1 + 4176);
if (0 == 0) goto L_001d04ac;
L_001d04a0:;
f12 = f20;
v0 = av1_fn_001cf668(f12);
L_001d04a8:;
v1 = *(s32 *)PS2_PTR(s1 + 4176);
L_001d04ac:;
if (v1 == 2) {
av1_fn_001cf8c0(s1, f20);
} else if (v1 == 0) {
v0 = *(s32 *)PS2_PTR(s1 + 0);
PS2_VU0_QMTC2(vf3, ((union { f32 f; s32 i; }){f20}).i);
PS2_VU0_LQC2(vf2, 128, v0);
PS2_VU0_LQC2(vf1, 64, v0);
PS2_VU0_VBC(mul, x, xyzw, vf2, vf2, vf3);
PS2_VU0_V3(add, xyzw, vf1, vf1, vf2);
PS2_VU0_SQC2(vf1, 64, v0);
}
*(f32 *)PS2_PTR(*(s32 *)PS2_PTR(s1 + 0) + 900) += *(f32 *)PS2_PTR(s1 + 3976) * f20;
return;
}
