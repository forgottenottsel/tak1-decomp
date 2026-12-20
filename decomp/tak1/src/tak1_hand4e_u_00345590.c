#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002b2da0(s32 a0);
extern void av1_fn_0021d348(s32 a0);

void func_00345590(s32 a0) {
if (*(s32 *)PS2_PTR(a0 + 496) != 0) {
s32 i;
for (i = 0; i < *(s32 *)PS2_PTR(a0 + 500); i++) {
s32 item = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 496) + i * 4);
if (item != 0) {
av1_fn_002b2da0(item);
}
*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 496)) = 0;
}
if (*(s32 *)PS2_PTR(a0 + 496) != 0) {
av1_fn_0021d348(*(s32 *)PS2_PTR(a0 + 496));
}
*(s32 *)PS2_PTR(a0 + 496) = 0;
*(s32 *)PS2_PTR(a0 + 500) = 0;
}
}
