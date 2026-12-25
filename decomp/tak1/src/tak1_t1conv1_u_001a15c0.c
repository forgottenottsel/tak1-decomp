#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00199388(void);
extern s32 av1_fn_002c3768(s32, s32, s32);
extern u8 av1_g_004442a8[];

s32 func_001A15C0(s32 a0) {
s32 a1 = 0;
s32 a2 = 0;
s32 s0 = 0;
s32 v0 = 0;
ps2_u128 q2 = PS2_U128_ZERO;
(void)a1;
(void)a2;
(void)s0;
(void)v0;
(void)q2;
(void)a0;
s0 = a0;
v0 = av1_fn_00199388();
{ int c5 = (v0 == 0);
a0 = (s32)0x440000U;
if (c5) goto L_001a15fc; }
a0 = PS2_ADDR(av1_g_004442a8);
*(s32 *)PS2_PTR(s0 + 1928) = PS2_U128_LO32((*(ps2_u128 *)PS2_PTR(s0 + 704)));
a1 = s0 + 512;
a2 = (s32)0x20000U;
v0 = av1_fn_002c3768(a0, a1, a2);
{ int c13 = (0 == 0);
v0 = 1;
if (c13) goto L_001a1600; }
L_001a15fc:;
v0 = 0;
L_001a1600:;
return v0;
return 0;
}
