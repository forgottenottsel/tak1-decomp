#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef s32 (*Fn_2dc0e8)(u8 *self, void *a1);
extern s32 av1_fn_002dfad8(u8 *self, void *a1);

s32 func_002DC0E8(u8 *self, void *a1) {
    u8 *o;
    s32 r;
    const u8 *vt;
    if (av1_fn_002dfad8(self, a1) != 0) {
        return 1;
    }
    o = (u8 *)PS2_PTR(*(s32 *)(self + 0x190));
    r = 0;
    if (o != NULL) {
        vt = (const u8 *)PS2_PTR(*(s32 *)(o + 0x40));
        r = (*(const Fn_2dc0e8 *)(vt + 0x34))(o + *(const s16 *)(vt + 0x30), a1) != 0;
    }
    return r;
}
