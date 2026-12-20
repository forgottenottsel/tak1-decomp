#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002d0d80(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern s32 av1_fn_002d1188(f32 *a0, f32 *a1, s32 a2, f32 f12, f32 f13);

s32 func_002D1250(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
f32 *p = (f32 *)PS2_PTR(a2);
f32 *q = (f32 *)PS2_PTR(a3);
s32 n = av1_fn_002d0d80(a0, a1, a2, a4, a5);
s32 i;
if (n < 0) return n;
for (i = 0; i < n; i += 2) {
if (av1_fn_002d1188(p, q, 1, p[0], p[1]) != 0) {
p[1] = q[0];
q[0] = 0.0f;
q[1] = 0.0f;
} else {
p[1] = p[0];
q[1] = -q[0];
}
q += 2;
p += 2;
}
return n;
}
