#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0032ec58(s32 a0, s32 a1, s32 a2);

static __inline__ void call_vt14(s32 o, s32 a1, s32 a2, s32 a3) {
    s32 vt = *(s32 *)PS2_PTR(o + 0x218);
    s32 base = o + 0x200;
    PS2_CALLFN(void, (s32, s32, s32, s32), *(s32 *)PS2_PTR(vt + 0x14))(base + *(s16 *)PS2_PTR(vt + 0x10), a1, a2, a3);
}

void av1_g50_00311128(s32 a0, s32 a1, s32 a2) {
    if (*(s32 *)PS2_PTR(a0 + 0x570) != 0) {
        call_vt14(a0, 0x20030, 0, 0);
        *(s32 *)PS2_PTR(a0 + 0x570) = 0;
    }
    av1_fn_0032ec58(a0, a1, a2);
    if (*(u8 *)PS2_PTR(a0 + 0x590) != 0) {
        ps2_u128 z;
        PS2_MMI_ZERO_NV(z);
        *(u8 *)PS2_PTR(a0 + 0x590) = 0;
        *(ps2_u128 *)PS2_PTR(a0 + 0x80) = z;
    }
}
