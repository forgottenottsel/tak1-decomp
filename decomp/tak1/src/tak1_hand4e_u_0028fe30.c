#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00380d34(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380e38(s32 a0, s32 a1, u32 a2);

static __inline__ void rm_28fe30(s32 v, s32 k) {
if (k < 0) {
k = *(s32 *)PS2_PTR(v + 4) - 1;
} else if (k >= *(s32 *)PS2_PTR(v + 4)) {
return;
}
{
s32 p, nx, n, c;
p = *(s32 *)PS2_PTR(v) + k * 4;
nx = k + 1;
n = *(s32 *)PS2_PTR(v + 4) - nx;
if (n > 0) av1_fn_00380d34(p, p + 4, n * 4);
c = *(s32 *)PS2_PTR(v + 4) - 1;
*(s32 *)PS2_PTR(v + 4) = c;
if (*(u8 *)PS2_PTR(v + 16) != 0) av1_fn_00380e38(*(s32 *)PS2_PTR(v) + c * 4, 0, 4);
}
}

static __inline__ s32 cnt_28fe30(s32 v) { return *(s32 *)PS2_PTR(v + 4); }

void func_0028FE30(s32 a0, s32 a1) {
s32 i;
if (a1 == 0) return;
for (i = cnt_28fe30(a0 + 24) - 1; i >= 0; i--) {
if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 24) + (i << 2)) == a1) {
rm_28fe30(a0 + 24, i);
*(s32 *)PS2_PTR(a0 + 4) -= 1;
}
}
}
