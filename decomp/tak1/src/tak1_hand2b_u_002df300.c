#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_002DF300(s32 a0) {
    while (*(s32 *)PS2_PTR(a0 + 168) != 0) {
        s32 h = *(s32 *)PS2_PTR(a0 + 168);
        s32 o = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(h + 12) + 4);
        s32 vt = *(s32 *)PS2_PTR(o);
        s32 fn = *(s32 *)PS2_PTR(vt + 20);
        PS2_CALLFN(void, (s32, s32), fn)(o + *(s16 *)PS2_PTR(vt + 16), h);
    }
}
