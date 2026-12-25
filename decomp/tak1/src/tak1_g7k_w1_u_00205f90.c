#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern s32 func_00205DC8(u8 *a0, s32 a1, ps2_u128 *a2, ps2_u128 *a3, f32 *a4);
extern void func_001C7368(u8 *p0);

void func_00205F90(u8 *a0, s32 a1) {
    ps2_u128 v0;
    ps2_u128 v1;
    f32 f;
    u8 *sub;

    if (func_00205DC8(a0, a1, &v0, &v1, &f) != 0) {
        u8 *t = a0 + 0x3e50;
        PS2_SQ(a0 + 0x40b0, v0);
        t[0x257] = 1;
        sub = t;
    } else {
        u8 *t = a0 + 0x3e50;
        t[0x257] = 0;
        sub = t;
    }
    PS2_SQ(sub + 0x240, v1);
    *(f32 *)(sub + 0x250) = f;
    func_001C7368(sub);
}
