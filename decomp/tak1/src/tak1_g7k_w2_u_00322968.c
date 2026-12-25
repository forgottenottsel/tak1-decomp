#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0042b300[];
extern s32 av1_fn_0021d158(s32 a0);
extern s32 av1_fn_002d57e8(s32 a0, u8 *a1, void *a2, s32 a3, s32 t0);

void func_00322968(u8 *a0, void *a1, s32 a2, s32 a3) {
    u8 *obj = *(u8 **)(a0 + 0x0c);
    s32 res;
    ps2_u128 q;

    if (obj != 0) {
        u8 *vt = *(u8 **)(obj + 0x14);
        s16 off = *(s16 *)(vt + 0x08);
        s32 fn = *(s32 *)(vt + 0x0c);
        PS2_CALLFN(void, (u8 *, s32), fn)(obj + off, 3);
    }
    res = av1_fn_002d57e8(av1_fn_0021d158(0x90), av1_g_0042b300, a1, a2, a3);
    *(s32 *)(a0 + 0x0c) = res;
    *(s32 *)(a0 + 0x04) = res;
    q = PS2_LQ(a1);
    *(s32 *)(a0 + 0x10) = 0;
    PS2_SQ(a0 + 0x40, q);
}
