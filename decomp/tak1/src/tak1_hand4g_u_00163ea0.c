#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern s32 av1_fn_002c2848(s32 a0);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);

void func_00163EA0(s32 a0, s32 a1) {
s32 v = av1_fn_002be098(a0, a1);
s32 list;
s32 e = 0;
s32 old;
s32 p;
u32 i;
av1_fn_002be098(a0, a1);
list = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 200) + 164) + 372);
for (i = 0; i < *(u32 *)PS2_PTR(list); i++) {
if (av1_fn_002c2848(*(s32 *)PS2_PTR(list + 12) + i * 28) == 0) {
s32 c = i * 28 + *(s32 *)PS2_PTR(list + 12);
if (*(s32 *)PS2_PTR(c + 16) == 2) { e = c; break; }
}
}
old = *(s32 *)PS2_PTR(e);
*(s32 *)PS2_PTR(e) = v;
p = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 372) + 4) + 8);
if (*(s32 *)PS2_PTR(p + 44) == *(s32 *)PS2_PTR(e + 8)) *(s32 *)PS2_PTR(p + 80) = v;
if (v != old) av1_fn_002bdf98(a0, a1, 4);
else av1_fn_002bdf98(a0, a1, 0);
}
