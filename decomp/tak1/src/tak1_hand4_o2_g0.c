#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32, s32);
extern s32 av1_fn_002a27b8(s32, s32 *, s32 *);
extern s32 av1_fn_002b4798(s32, s32, s32, s32, f32);
extern s32 av1_fn_002be150(s32, s32, u8 *);
extern s32 av1_fn_002deb90(s32, s32, f32);
extern void av1_fn_0021d348(s32);

void func_00308B88(s32 a0, s32 a1) {
u8 owned;
s32 s3 = *(s32 *)PS2_PTR(a0 + 200);
s32 h = av1_fn_002be150(a0, a1, &owned);
f32 v = av1_fn_002be0f8(a0, a1);
if (h != -1) {
av1_fn_002deb90(s3 + 196, h, v);
}
if (owned && h != 0) {
av1_fn_0021d348(h);
}
}
const char *func_00385460(const char *s, char c) {
const char *last = 0;
while (*s) {
if (*s == c) last = s;
s++;
}
return *s == c ? s : last;
}
