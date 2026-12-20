#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042820c;
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);

static __inline__ s32 get_16c5f8(s32 o) {
    s32 vt;
    if (o == 0) return 0;
    vt = *(s32 *)PS2_PTR(o + 0xc);
    return PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(vt + 0x2c))(o + *(s16 *)PS2_PTR(vt + 0x28));
}

void func_0016C5F8(s32 a0, s32 a1) {
    s32 r = 0;
    s32 g = av1_g_0042820c;
    if (get_16c5f8(*(s32 *)PS2_PTR(g + 0x84)) == 12) {
        r = *(u8 *)PS2_PTR(*(s32 *)PS2_PTR(g + 0x84) + 0x25);
    }
    av1_fn_002bdf98(a0, a1, r);
}
