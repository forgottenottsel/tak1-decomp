#include "ps2_vu0_mmi.h"

void func_0036A6A8(s32 *p, s32 a1, s64 x) {
p[2] = a1;
p[3] = 0;
p[0] = (s32)(x & 0xffffffffULL);
p[1] = (s32)(x >> 32);
}
