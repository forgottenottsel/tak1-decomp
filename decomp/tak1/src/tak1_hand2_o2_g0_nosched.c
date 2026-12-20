#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001f9898(s32, s32);

void func_001F9150(s32 a0) {
    s32 buf[4];
    s32 obj, vt, fn, m;
    av1_fn_001f9898(a0 + 16, 20);
    m = *(s32 *)PS2_PTR(a0);
    buf[0] = 0;
    obj = *(s32 *)PS2_PTR(m + 1052);
    vt = *(s32 *)PS2_PTR(obj + 4);
    fn = *(s32 *)PS2_PTR(vt + 12);
    PS2_CALLFN(void, (s32, s32, s32), fn)(obj + *(s16 *)PS2_PTR(vt + 8), PS2_ADDR(buf), obj);
    *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 40) = 0;
}
