#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_003e7298[];
extern s32 av1_g_0042d2c4;
extern s32 av1_g_0042d2c8;

static __inline__ void Z0(u8 *g) { *(s32 *)g = 0; }

void func_0033F798(void) {
    s32 o = av1_g_0042d2c4;
    s32 i;
    for (i = 15; i > 0; i--) ((s32 *)av1_g_003e7298)[i] = ((s32 *)av1_g_003e7298)[i - 1];
    while (o != 0) {
        s32 vt;
        *(u8 *)PS2_PTR(o + 0x19c) = 0;
        vt = *(s32 *)PS2_PTR(o + 0x1a0);
        PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 0x44))(o + *(s16 *)PS2_PTR(vt + 0x40));
        o = *(s32 *)PS2_PTR(o + 0x194);
    }
    Z0(av1_g_003e7298);
    av1_g_0042d2c4 = 0;
    av1_g_0042d2c8 = 0;
}
