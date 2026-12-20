#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00108528(s32, s32, s32, s32);
extern s32 av1_fn_0010b390(s32, s32, s32, s32);
extern s32 av1_fn_0010b4e0(s32, s32);
extern s32 av1_fn_0010cae0(s32, s32);
extern s32 av1_fn_0010cf60();
extern s32 av1_fn_0010d008(s32, s32);
extern s32 av1_fn_0011dc30(s32, s32, s32, s32);
extern s32 av1_fn_0011de60(s32, s32, s32, s32);
extern s32 av1_fn_00141438(s32);
extern s32 av1_fn_00143928(s32, s32);
extern s32 av1_fn_00151690(s32, s32);
extern s32 av1_fn_00184770(s32);
extern s32 av1_fn_00184798(s32, f32);
extern s32 av1_fn_001847e8(s32, s32);
extern s32 av1_fn_00186510(void);
extern s32 av1_fn_00189ad8(s32, s32);
extern s32 av1_fn_0018aca8(s32);
extern s32 av1_fn_00196b58(s32, s32);
extern s32 av1_fn_001a76f8(s32);
extern s32 av1_fn_001c1950(void);
extern s32 av1_fn_001c19a0(s32, s32, s32, s32);
extern s32 av1_fn_001c2978();
extern s32 av1_fn_001c29c0(s32, s32);
extern s32 av1_fn_001c2a08(s32, s32);
extern s32 av1_fn_001c3850(s32, s32, s32);
extern s32 av1_fn_001c38e0(s32, s32, s32);
extern s32 av1_fn_001c48a8(s32, s32);
extern s32 av1_fn_001cde40(s32, s32);
extern s32 av1_fn_001f6818(s32);
extern s32 av1_fn_001f6f08(s32, s32, s32);
extern s32 av1_fn_001fc480(void);
extern s32 av1_fn_001fc550(void);
extern s32 av1_fn_00202b48(s32, s32, f32);
extern s32 av1_fn_002084d0(s32, s32, s32);
extern s32 av1_fn_0020d3f0(s32, s32);
extern s32 av1_fn_0020d410(s32, s32);
extern s32 av1_fn_002126d0(s32, s32, s32, s32, f32);
extern s32 av1_fn_002175c8(s32, s32, s32);
extern s32 av1_fn_00217620(s32, s32, s32, s32);
extern s32 av1_fn_0021ca78(s32, s32, s32);
extern s32 av1_fn_0021d158(s32);
extern s32 av1_fn_0021d208(s32, s32, s32);
extern s32 av1_fn_0021d2b8(s32, s32);
extern s32 av1_fn_0021d348(s32, s32);
extern s32 av1_fn_0021f030(s32, s32);
extern s32 av1_fn_0021f078(s32, s32, s32, s32);
extern s32 av1_fn_00226b80(s32, s32);
extern s32 av1_fn_00246508(s32, s32, s32);
extern s32 av1_fn_0025e420(s32, s32);
extern s32 av1_fn_0026d3d0(s32, s32);
extern s32 av1_fn_0026df90(s32, s32);
extern s32 av1_fn_002878b0(s32, s32, s32);
extern s32 av1_fn_00287fe0(s32, s32, f32, f32);
extern s32 av1_fn_00298cc0(s32);
extern s32 av1_fn_0029b158(s32, s32);
extern s32 av1_fn_002adeb8(s32, s32, s32, s32);
extern s32 av1_fn_002ae118(void);
extern s32 av1_fn_002b3428(void);
extern s32 av1_fn_002b35b0(void);
extern s32 av1_fn_002be098(void);
extern s32 av1_fn_002be908();
extern s32 av1_fn_002c0900(s32, s32, s32);
extern s32 av1_fn_002c1950(s32, s32);
extern s32 av1_fn_002c5ee0(s32, s32, s32);
extern s32 av1_fn_002c5f90(s32, f32, f32);
extern s32 av1_fn_002d4e88(void);
extern s32 av1_fn_002d9a48(s32, s32, s32);
extern s32 av1_fn_002dee40(s32, s32);
extern s32 av1_fn_002df5d8(s32);
extern s32 av1_fn_002df6e8(s32, s32);
extern s32 av1_fn_002eff90(s32);
extern s32 av1_fn_0030beb8(s32, s32);
extern s32 av1_fn_0032b900(s32);
extern s32 av1_fn_0032ee80(s32);
extern s32 av1_fn_0032f068(s32, s32);
extern s32 av1_fn_00331c98(s32, s32, s32, s32);
extern s32 av1_fn_00333648(s32);
extern s32 av1_fn_00333a40(s32, s32);
extern s32 av1_fn_0033c3e0(s32);
extern s32 av1_fn_0034ffa0(void);
extern s32 av1_fn_003522c0(s32, s32);
extern s32 av1_fn_00362248(s32);
extern s32 av1_fn_00362d68(s32);
extern s32 av1_fn_0036de30(s32, s32, s32, s32);
extern s32 av1_fn_0036dfa0(s32);
extern s32 av1_fn_0036e0f0(s32, s32, s32);
extern s32 av1_fn_0036e210(s32, s32, s32);
extern s32 av1_fn_0036e400(s32, s32, s32);
extern s32 av1_fn_0036e750(s32, s32, s32, s32);
extern s32 av1_fn_00380e38(s32, s32, s32);
extern s32 av1_fn_00381438(s32);
extern s32 av1_fn_003821d0(s32, s32, s32, s32);

s32 func_001F6E80(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 a2 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
int fcc = 0;
(void)v0;
(void)v1;
(void)a2;
(void)f0;
(void)f1;
(void)a0;
(void)a1;
v1 = *(s32 *)PS2_PTR(a0 + 0);
v1 = *(s32 *)PS2_PTR(v1 + 15944);
v0 = *(s32 *)PS2_PTR(v1 + 792);
v0 = v0 ^ 0x14;
{ int c6 = (v0 == 0);
a2 = 0;
if (c6) goto L_001f6ebc; }
v0 = *(s32 *)PS2_PTR(v1 + 800);
v0 = v0 ^ 0x14;
{ int c10 = (v0 == 0);
if (c10) { a2 = 1; goto L_001f6ec0; } }
v0 = *(s32 *)PS2_PTR(v1 + 264);
{ int c13 = (v0 == 0);
v0 = a2 & 0xff;
if (c13) goto L_001f6ec4; }
L_001f6ebc:;
a2 = 1;
L_001f6ec0:;
v0 = a2 & 0xff;
L_001f6ec4:;
{ int c17 = (v0 != 0);
v0 = 0;
if (c17) goto L_001f6efc; }
v0 = *(s32 *)PS2_PTR(a0 + 176);
{ int c20 = (a1 != v0);
if (c20) goto L_001f6ef4; }
f1 = *(f32 *)PS2_PTR(a0 + 164);
f0 = 0.0f;
fcc = f1 == f0;
{ int c27 = (!fcc);
v0 = 0;
if (c27) goto L_001f6efc; }
L_001f6ef4:;
v0 = av1_fn_001f6f08(a0, a1, a2);
L_001f6efc:;
return v0;
return 0;
}
s32 func_00208448(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 a2 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
int fcc = 0;
(void)v0;
(void)v1;
(void)a2;
(void)f0;
(void)f1;
(void)a0;
(void)a1;
v1 = *(s32 *)PS2_PTR(a0 + 0);
v1 = *(s32 *)PS2_PTR(v1 + 15944);
v0 = *(s32 *)PS2_PTR(v1 + 792);
v0 = v0 ^ 0x14;
{ int c6 = (v0 == 0);
a2 = 0;
if (c6) goto L_00208484; }
v0 = *(s32 *)PS2_PTR(v1 + 800);
v0 = v0 ^ 0x14;
{ int c10 = (v0 == 0);
if (c10) { a2 = 1; goto L_00208488; } }
v0 = *(s32 *)PS2_PTR(v1 + 264);
{ int c13 = (v0 == 0);
v0 = a2 & 0xff;
if (c13) goto L_0020848c; }
L_00208484:;
a2 = 1;
L_00208488:;
v0 = a2 & 0xff;
L_0020848c:;
{ int c17 = (v0 != 0);
v0 = 0;
if (c17) goto L_002084c4; }
v0 = *(s32 *)PS2_PTR(a0 + 16);
{ int c20 = (a1 != v0);
if (c20) goto L_002084bc; }
f1 = *(f32 *)PS2_PTR(a0 + 20);
f0 = 0.0f;
fcc = f1 == f0;
{ int c27 = (!fcc);
v0 = 0;
if (c27) goto L_002084c4; }
L_002084bc:;
v0 = av1_fn_002084d0(a0, a1, a2);
L_002084c4:;
return v0;
return 0;
}
