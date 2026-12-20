#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c6828(s32, s32);
extern s32 av1_fn_00380ef8();
extern u8 av1_g_0042b070[];
extern u8 av1_g_0042b078[];

s32 func_00206DD0(s32 a0) {
    f32 buf[8];
    s32 obj;
    s32 vt;
    obj = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 1056);
    vt = *(s32 *)PS2_PTR(obj + 4);
    PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 20))(obj + *(s16 *)PS2_PTR(vt + 16), PS2_ADDR(buf));
    return 0.0f <= buf[0];
}
