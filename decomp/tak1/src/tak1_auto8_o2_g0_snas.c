#include "ps2_types.h"

void func_0036A658(s32 *p, s64 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3)
{
    p[0] = (t2 << 15) | t3;
    p[1] = (t1 << 14) | (t0 << 15) | (a3 << 26) | (a2 << 28);
    p[2] = (s32)(a1 & 0xffffffffU);
    p[3] = (s32)(a1 >> 32);
}
