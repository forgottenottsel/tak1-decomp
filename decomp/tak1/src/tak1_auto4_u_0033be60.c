#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_0033BE60(s32 a0) {
    s32 x = *(s32 *)PS2_PTR(a0 + 0x8000 + 0x32c4);
    if (x != 0) {
        s32 vt = *(s32 *)PS2_PTR(x + 0x10);
        s32 ov = *(s32 *)PS2_PTR(a0 + 0x1a0) + 0x488;
        s32 self = a0 + *(s16 *)PS2_PTR(ov);
        s32 v = PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(vt + 0xa4))(x + *(s16 *)PS2_PTR(vt + 0xa0));
        PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(ov + 4))(self, v);
    }
}
