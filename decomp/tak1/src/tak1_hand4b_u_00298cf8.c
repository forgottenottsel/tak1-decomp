#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_00298CF8(s32 n) {
s32 par = *(s32 *)PS2_PTR(n + 12);
s32 c;
if (n == *(s32 *)PS2_PTR(par + 4)) {
*(s32 *)PS2_PTR(par + 4) = *(s32 *)PS2_PTR(n + 8);
} else {
for (c = *(s32 *)PS2_PTR(par + 4); *(s32 *)PS2_PTR(c + 8) != n; c = *(s32 *)PS2_PTR(c + 8)) {} *(s32 *)PS2_PTR(c + 8) = *(s32 *)PS2_PTR(n + 8);
}
*(s32 *)PS2_PTR(n + 12) = 0;
}
