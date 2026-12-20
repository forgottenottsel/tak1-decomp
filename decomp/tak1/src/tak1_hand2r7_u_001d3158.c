#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_001D3158(s32 a0, s32 a1, f32 f) {
    s32 p = a0 + 0x10;
    s32 vt;
    *(s32 *)PS2_PTR(a0 + 0x1388) = p;
    vt = *(s32 *)PS2_PTR(p + 4);
    PS2_CALLFN(void, (s32, s32, f32), *(s32 *)PS2_PTR(vt + 0x1c))(p + *(s16 *)PS2_PTR(vt + 0x18), a1, f);
}
