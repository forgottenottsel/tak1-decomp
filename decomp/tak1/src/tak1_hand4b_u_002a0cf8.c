#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00441308[];

void func_002A0CF8(void) {
s32 n;

av1_g_00441308[77] = 0;
for (n = *(s32 *)(av1_g_00441308 + 20); n != 0; n = *(s32 *)PS2_PTR(n)) {
s32 f = *(s32 *)PS2_PTR(n + 16);
if (f & 8) {
if (f & 1) {
av1_g_00441308[77] = 1;
return;
}
}
}
}
