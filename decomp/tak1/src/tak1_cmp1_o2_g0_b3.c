#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158();
extern s32 av1_fn_0021d208(s32);
extern s32 av1_fn_0021d2b8(void);
extern s32 av1_fn_0021d348(s32, s32, s32, s32);
extern s32 av1_fn_002832a8(s32, s32, s32, s32);
extern s32 av1_fn_002866f8(s32);
extern s32 av1_fn_002867a0(s32, s32, s32);
extern s32 av1_fn_002873f0(s32, s32);
extern s32 av1_fn_00287410(void);
extern s32 av1_fn_002d2be0(s32, s32);
extern s32 av1_fn_002d3080(s32, s32);
extern s32 av1_fn_002d30f0(s32, s32, s32);
extern s32 av1_fn_002d3200(s32, s32, s32, s32);
extern s32 av1_fn_0030d3c8();
extern s32 av1_fn_00322a98(s32, s32, s32);
extern s32 av1_fn_0032f1c0(s32, s32, s32);
extern s32 av1_fn_00380e38(s32, s32, s32);
extern s32 av1_fn_003811d0(void);
extern s32 av1_fn_0038131c(s32, s32, s32, s32);
extern s32 av1_fn_00385298(s32, s32, s32, s32);

s32 func_001C3050(s32 a0, s32 a1, s32 a2) {
s32 v0 = 0;
s32 v1 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 t1 = 0;
(void)v0;
(void)v1;
(void)a3;
(void)t0;
(void)t1;
(void)a0;
(void)a1;
(void)a2;
t1 = a0;
{ int c3 = (a2 == 0);
*(s8 *)PS2_PTR(a0 + 0) = 0;
if (c3) goto L_001c312c; }
a3 = *(s8 *)PS2_PTR(a2 + 0);
{ int c6 = (a3 == 0);
if (c6) goto L_001c3130; }
{ int c8 = (a1 == 0);
if (c8) goto L_001c3124; }
v0 = *(s8 *)PS2_PTR(a1 + 0);
{ int c11 = (v0 == 0);
v0 = 47;
if (c11) goto L_001c3124; }
{ int c13 = (a3 == v0);
v1 = a2;
if (c13) goto L_001c30bc; }
v0 = 92;
{ int c16 = (a3 == v0);
t0 = 47;
if (c16) goto L_001c3124; }
a3 = 92;
v1 = v1 + 1;
L_001c30a0:;
v0 = *(s8 *)PS2_PTR(v1 + 0);
{ int c21 = (v0 == 0);
if (c21) { v1 = *(s8 *)PS2_PTR(v1 + 0); goto L_001c30c0; } }
{ int c23 = (v0 == t0);
if (c23) { v1 = *(s8 *)PS2_PTR(v1 + 0); goto L_001c30c0; } }
{ int c25 = (v0 != a3);
if (c25) { v1 = v1 + 1; goto L_001c30a0; } }
L_001c30bc:;
v1 = *(s8 *)PS2_PTR(v1 + 0);
L_001c30c0:;
v0 = 92;
{ int c29 = (v1 == v0);
v0 = 47;
if (c29) goto L_001c3124; }
{ int c31 = (v1 == v0);
v1 = a1;
if (c31) goto L_001c3124; }
v0 = *(s8 *)PS2_PTR(v1 + 0);
{ int c34 = (v0 == 0);
a3 = *(u8 *)PS2_PTR(v1 + 0);
if (c34) goto L_001c30fc; }
L_001c30e0:;
*(s8 *)PS2_PTR(a0 + 0) = a3;
v1 = v1 + 1;
a0 = a0 + 1;
v0 = *(s8 *)PS2_PTR(v1 + 0);
{ int c41 = (v0 != 0);
a3 = *(u8 *)PS2_PTR(v1 + 0);
if (c41) goto L_001c30e0; }
L_001c30fc:;
v0 = (u32)t1 < (u32)a0;
{ int c44 = (v0 == 0);
v0 = 47;
if (c44) goto L_001c3124; }
v1 = *(s8 *)PS2_PTR(a0 + -1);
{ int c47 = (v1 == v0);
v0 = 92;
if (c47) goto L_001c3124; }
{ int c49 = (v1 == v0);
if (c49) goto L_001c3124; }
*(s8 *)PS2_PTR(a0 + 0) = v0;
a0 = a0 + 1;
L_001c3124:;
a1 = a2;
v0 = av1_fn_0038131c(a0, a1, a2, a3);
L_001c312c:;
L_001c3130:;
return v0;
return 0;
}
