#include "ps2_types.h"
typedef u8 *(*Fn)(u8 *, s32);
u8 *func_001BD128(u8 *self, s32 a1) {
    u8 *o, *r;
    const u8 *vt;
    if (a1 == *(s32 *)(self + 0x28)) return 0;
    o = *(u8 **)(self + 0x428);
    vt = *(const u8 **)(o + 4);
    r = (*(const Fn *)(vt + 0x7c))(o + *(const s16 *)(vt + 0x78), a1);
    if (r == 0) return self + 0x1f0;
    return r;
}
