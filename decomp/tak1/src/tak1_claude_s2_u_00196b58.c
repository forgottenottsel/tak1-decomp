#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct VtA_196b58 {
    u8 pad0[0x10];
    s16 d10;
    s16 p12;
    s32 f14;
};

struct VtB_196b58 {
    u8 pad0[8];
    s16 d8;
    s16 pa;
    s32 fc;
};

union Vt_196b58 {
    struct VtA_196b58 a;
    struct VtB_196b58 b;
};

struct Child_196b58 {
    u8 pad0[0x40];
    s32 vt; /* union Vt_196b58 * */
};

s32 func_00196B58(u8 *self, s32 idx) {
    s32 off = idx << 2;
    u8 *base = self + 0x650;
    struct Child_196b58 **p = (struct Child_196b58 **)(base + off);

    PS2_CALLFN(s32, (void *), ((union Vt_196b58 *)PS2_PTR((*p)->vt))->a.f14)((u8 *)*p + ((union Vt_196b58 *)PS2_PTR((*p)->vt))->a.d10);
    if (*p != 0) {
        PS2_CALLFN(void, (void *, s32), ((union Vt_196b58 *)PS2_PTR((*p)->vt))->b.fc)((u8 *)*p + ((union Vt_196b58 *)PS2_PTR((*p)->vt))->b.d8, 3);
    }
    *p = 0;
    return 0;
}
