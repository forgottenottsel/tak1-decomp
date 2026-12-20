#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_001EFD70(s32 a0) {
    ps2_u128 buf[4];
    f32 out[4];
    ps2_u128 q;
    s32 e;
    s32 vt;
    ((s32 *)buf)[1] = 0;
    e = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x3f4);
    vt = *(s32 *)PS2_PTR(e + 4) + 0x10;
    PS2_CALLFN(void, (s32, void *), *(s32 *)PS2_PTR(vt + 4))(e + *(s16 *)PS2_PTR(vt), buf);
    e = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x3f8);
    q = buf[1];
    PS2_MMI_PROT3W_W1_NV(out[0], q);
    vt = *(s32 *)PS2_PTR(e + 4) + 8;
    PS2_CALLFN(void, (s32, void *), *(s32 *)PS2_PTR(vt + 4))(e + *(s16 *)PS2_PTR(vt), out);
}
