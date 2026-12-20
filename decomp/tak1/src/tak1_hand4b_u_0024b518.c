#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_00248b80(s32);
extern void av1_fn_00248bd0(s32, s32, s32);

s32 func_0024B518(s32 p, s32 a1, s32 *sizes, s32 base) {
s32 n;
s32 e;
s32 i;
s32 addr;
*(s32 *)PS2_PTR(p) = a1;
e = p + 4;
n = 31;
do {
av1_fn_00248b80(e);
n--;
e += 36;
} while (n != -1);
*(s32 *)PS2_PTR(p + 1156) = 0;
addr = base;
for (i = 0; i < 32; i++) {
if (sizes[i] != 0) {
av1_fn_00248bd0(p + 4 + *(s32 *)PS2_PTR(p + 1156) * 36, 1 << i, addr);
addr += sizes[i];
*(s32 *)PS2_PTR(p + 1156) += 1;
}
}
return p;
}
